#include <lexiler.hpp>


namespace lex {
	namespace parse {
		const CVariableDefinition VARIABLE_DEFINITIONS[VARIABLE_GOODCOUNT] = {
			{.name = "void", .type = VARIABLE_VOID},
			{.name = "byte", .type = VARIABLE_BYTE },
			{.name = "char", .type = VARIABLE_BYTE},
			//{ .name = "short", .m_Metadata = {.isSigned = true} }
			{.name = "int", .type = VARIABLE_INT },
			//{ .name = "long", .m_Metadata = {.isSigned = true} }
			{.name = "float", .type = VARIABLE_FLOAT},
			{.name = "double", .type = VARIABLE_DOUBLE }
		};

		bool CVariableDefinition::InString(string& p_Name, EVariableType* p_OutType) {
			for (u8 i = 0; i < VARIABLE_GOODCOUNT;i++) {
				const CVariableDefinition& v = VARIABLE_DEFINITIONS[i];
				if (p_Name == v.name) {
					if(p_OutType)
						*p_OutType = v.type;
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



		CLexiler::CLexiler() {
			class CW_Module : public CKey_Word {
			public:
				CW_Module() {
					m_Word = "module";
				}


				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					size_t s = p_Keywords.size();
					_minimumArgs(2, s);
					string& nextValue = p_Keywords.at(p_MyIndex + 1);
					if (nextValue == "import" || nextValue == "export") {
						string& packageName = p_Keywords.at(p_MyIndex + 2);
						bool importing = (nextValue == "import");
						std::println("{} a module called {}!", (importing ? "Importing" : "Exporting"), packageName);
						return { CKeyword{.m_Instruction = KW_MODULE, .m_SubType = SUB_MODULE_IMPORT, .m_Values = {packageName}} };

					}
					return keywords_t();
				}
			};
			m_AllWords.push_back(new CW_Module());
			class CW_Return : public CKey_Word {
			public:
				CW_Return() {
					m_Word = "return";
				}

				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					vector<any> values;
					if (p_Keywords.size() == 2) {
						if (p_Keywords[1][0] == '\"') {
							values.push_back(VARIABLEKW_STRINGLITERAL);
						}
						else if (p_Keywords[1].contains(".")) {
							values.push_back(VARIABLEKW_FLOATLITERAL);
						}
						else {
							values.push_back(VARIABLEKW_INTLITERAL);
						}
						std::println("Returning {}!", p_Keywords[1]);
					}

					return { CKeyword{.m_Instruction = KW_RETURN, .m_Values = values} };
				}
			};
			m_AllWords.push_back(new CW_Return());
			class CL_BeginExpr : public CKey_Letter {
			public:
				CL_BeginExpr() {
					m_Letter = '{';
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					return { CKeyword{.m_Instruction = KW_EXPRESSION, .m_SubType = SUB_EXPRESSION_BEGIN} };
				}
				
			};
			m_AllLetters.push_back(new CL_BeginExpr());
			class CL_EndExpr : public CKey_Letter {
			public:
				CL_EndExpr() {
					m_Letter = '}';
				}
				keywords_t Parse(vector<string>& p_Keywords, size_t p_MyIndex) override {
					return { CKeyword{.m_Instruction = KW_EXPRESSION, .m_SubType = SUB_EXPRESSION_END} };
				}
				
			};
			m_AllLetters.push_back(new CL_EndExpr());

		}
	}
}