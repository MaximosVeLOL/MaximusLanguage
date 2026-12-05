#include <lexiler.hpp>


namespace lex {
	namespace parse {
		const char* VARIABLE_DEFINITIONS[VARIABLE_BASICCOUNT] = {
			"void",
			"char",
			"int",
			"float",
			"double",
		};

		bool NameMatchesBasicType(string& p_Name, EVariableType* p_OutType) {
			for (u8 i = 0; i < VARIABLE_BASICCOUNT;i++) {
				const char*& v = VARIABLE_DEFINITIONS[i];
				if (p_Name == v) {
					if(p_OutType)
						*p_OutType = static_cast<EVariableType>(i);
					return true;
				}
			}
#ifdef _DEBUG
			if (p_OutType) {
				if (*p_OutType != VARIABLE_VOID) {
					std::println("You forgot to set p_OutType to void by default! Fixing it...");
					*p_OutType = VARIABLE_VOID;
				}
			}
#endif
			return false;
		}

		u8 GetTypeFromString(string& p_TypeName, void* p_OutType) {
			if (NameMatchesBasicType(p_TypeName, static_cast<EVariableType*>(p_OutType))) {
				return 1;
			}


			return 0;
		}



		CLexiler::CLexiler() {
			class CW_Module : public CKey_Word {
			public:
				CW_Module() {
					m_Word = "module";
				}


				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					size_t s = p_Keywords.size();
					_minimumArgs(2, s);
					string& nextValue = p_Keywords[p_MyIndex + 1];

					if (nextValue == "import" || nextValue == "export") {
						string& packageName = p_Keywords.at(p_MyIndex + 2);
						bool importing = (nextValue == "import");
						std::println("{} a module called {}!", (importing ? "Importing" : "Exporting"), packageName);
						return { CKeyword{.m_Type = KW_MODULE, .m_SubType = SUB_MODULE_IMPORT, .m_Values = {packageName}} };

					}
					return keywords_t();
				}
			};
			m_AllWords.push_back(new CW_Module());
			class CL_LeftParenth : public CKey_Letter {
			public:
				CL_LeftParenth() {
					m_Letter = '(';
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					//There can be many ways a parenthesis can be used in.
					//1. A function call (std::println("Hello world") )
					//2. A function definition (already taken care of BTW)
					//3. An expression (  (u8)(0 + 0)  )
					//This here is so stupid, and I hate it. We are only going to do function calls for now.


					string& line = p_Keywords[p_MyIndex];

					size_t leftIndex = line.find_first_of('(');
					string funcName = line.substr(0, leftIndex);
					string paramString = line.substr(leftIndex + 1, (line.find_last_of(')') - (leftIndex + 1)));
					vector<CHypoVariable> arguments;
					bool inTerritory = false;
					size_t prevI = 0;
					for (size_t i = 0; i < paramString.length();i++) {
						char& cur = paramString[i];
						switch (cur) {

						case ',': {
							string curArg = paramString.substr(prevI, (i - prevI));

							CHypoVariable toAdd("parameter", curArg);
								
							arguments.push_back(toAdd);
							prevI = i + 1;
						}	break;

						case '(':
							inTerritory = true;
							break;

						case ')':
							inTerritory = false;
							break;

						case '\"':
							inTerritory = !inTerritory;
							break;
						}
					}
					std::println("Going to call a function called ({}) with {} arguments", funcName, arguments.size());
					return { CKeyword{.m_Type = KW_USE, .m_SubType = SUB_USE_FUNCTION, .m_Values = {funcName, arguments} } };

				}
			};
			m_AllLetters.push_back(new CL_LeftParenth());
			class CW_Return : public CKey_Word {
			public:
				CW_Return() {
					m_Word = "return";
				}

				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					vector<any> values;
					if (p_Keywords.size() == 2) {

						values.push_back(IdentifyExpression(p_Keywords[1]));
						//std::println("Returning {}!", p_Keywords[1]);
					}
					values.push_back(p_Keywords[1]);

					return { CKeyword{.m_Type = KW_RETURN, .m_Values = values} };
				}
			};
			m_AllWords.push_back(new CW_Return());
			class CL_BeginExpr : public CKey_Letter {
			public:
				CL_BeginExpr() {
					m_Letter = '{';
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					return { CKeyword{.m_Type = KW_EXPRESSION, .m_SubType = SUB_EXPRESSION_BEGIN} };
				}
				
			};
			m_AllLetters.push_back(new CL_BeginExpr());
			class CL_EndExpr : public CKey_Letter {
			public:
				CL_EndExpr() {
					m_Letter = '}';
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					return { CKeyword{.m_Type = KW_EXPRESSION, .m_SubType = SUB_EXPRESSION_END} };
				}
				
			};
			m_AllLetters.push_back(new CL_EndExpr());
			class CW_OperatorPlusEqual : public CKey_Word {
			public:
				CW_OperatorPlusEqual() {
					m_Word = "+=";
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					//There should atleast be 3 key words total:
					//variable += value;
					//AssertCondition(p_Keywords.size() == 3, "Keywords size is not equal to 3! (got {})", p_Keywords.size());
					if (p_Keywords.size() != 3)
						throw CCompError("Expected 3 operands when using \'+=\' operator");
					string& var = p_Keywords[0];
					string& plusEqual = p_Keywords[1];
					string& addition = p_Keywords[2];


					return {
						//CKeyword{.m_Type = KW_USE, .m_SubType = SUB_USE_VARIABLE, .m_Values = {var} },
						CKeyword{.m_Type = KW_OPERATION, .m_SubType = SUB_OP_ADD, .m_Values = {var, addition}}
					};
				}
			};
			m_AllWords.push_back(new CW_OperatorPlusEqual());
			class CW_OperatorMinusEqual : public CKey_Word {
			public:
				CW_OperatorMinusEqual() {
					m_Word = "-=";
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					//There should atleast be 3 key words total:
					//variable += value;
					//AssertCondition(p_Keywords.size() == 3, "Keywords size is not equal to 3! (got {})", p_Keywords.size());
					if (p_Keywords.size() != 3)
						throw CCompError("Expected 3 operands when using \'+=\' operator");
					string& var = p_Keywords[0];
					string& plusEqual = p_Keywords[1];
					string& addition = p_Keywords[2];


					return {
						//CKeyword{.m_Type = KW_USE, .m_SubType = SUB_USE_VARIABLE, .m_Values = {var} },
						CKeyword{.m_Type = KW_OPERATION, .m_SubType = SUB_OP_SUB, .m_Values = {var, addition}}
					};
				}
			};
			m_AllWords.push_back(new CW_OperatorMinusEqual());
			class CW_Define : public CKey_Word {
			public:
				CW_Define() {
					m_Word = "#define";
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					//We expect this(#define type name = value;)

					if (p_Keywords.size() < 4) {
						throw CCompError("Expected 4 operands");
					}
					const char* TYPES[] = {
						"type",
						"expr",
						"value"
					};
					string& type = p_Keywords[1];
					string& name = p_Keywords[2];
					string value;
					for (size_t hack = 4; hack < p_Keywords.size();hack++) {
						value += p_Keywords[hack];
						if (hack < p_Keywords.size() - 1)
							value += " ";
					}

					u8 i = 0;
					for (; i < 3;i++) {
						if (type == TYPES[i]) {
							break;
						}
					}
					m_Parent->m_UserDefs.push_back(CUserDefinition{.type = static_cast<EDefinitionType>(i), .name = name, .identity = CIdentity::varvalue_from_string(value) });
					return { CKeyword{.m_Type = KW_NOTHING} };
				}
			};
			m_AllWords.push_back(new CW_Define());


			for (CKey_Word*& w : m_AllWords) {
				w->m_Parent = this;
			}
			for (CKey_Letter*& w : m_AllLetters) {
				w->m_Parent = this;
			}
		}
	}
}