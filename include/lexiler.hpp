#pragma once

#include <types.hpp>
#include <vector>
#include <string>
#include <stdexcept>
#include <format>
#include <print>
#include <any>
#include <filesystem>
#include <fstream>
#include <string_view>
#include <runtime.hpp>

namespace fs = std::filesystem;

using string = std::string;
template<typename T>
using vector = std::vector<T>;
using any = std::any;
using std::any_cast;
using std::string_view;


namespace lex {

	enum EKeyword : u8 {
		KW_NOTHING,
		//Define variables, structures, functions, ect
		KW_DEFINE,
		//Use the defines (use the variable's value, call a function, ect
		KW_USE,
		//use an operator, AKA math functions, ==, =, 
		KW_OPERATION,
		//Math expressions, (1 + 2)
		KW_EXPRESSION,
		//Everything module related, like import export and public and private
		KW_MODULE,
		//Return (in functions)
		KW_RETURN,
		//Compare values (1 == 1), (2 == 2), (2 < 3), ect.
		KW_COMPARE,
		//Raw values (0, "string", [], {}, ect.)
		KW_RAWEXPRESSION,

	};
#define DEFINE_SUBTYPES_BEGIN(enumIndex) enum E_##enumIndex##_SubTypes : u8 {

#define DEFINE_SUBTYPES_END };

#pragma region Sub Types (Sorted by enum index)
	DEFINE_SUBTYPES_BEGIN(KW_DEFINE)
		SUB_DEFINE_VARIABLE, //int var = 0;
		SUB_DEFINE_FUNCTION, //int main();
		SUB_DEFINE_STRUCTURE, //struct ...
		SUB_DEFINE_EXPRESSION, //#define in C++
		DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_USE)
		SUB_USE_VARIABLE,
		SUB_USE_FUNCTION,
		SUB_USE_STRUCTURE, //Define a struct variable?
		SUB_USE_EXPRESSION //Copy paste an expression?
		//SUB_USE_

		DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_OPERATION)
		SUB_OP_ADD,
		SUB_OP_SUB,
		SUB_OP_MUL,
		SUB_OP_DIV,
		SUB_OP_POW,
		SUB_OP_SQRT,
		SUB_OP_CMP,
		SUB_OP_EQUALS

		DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_EXPRESSION)
		SUB_EXPRESSION_BEGIN = 0,
		SUB_EXPRESSION_END,
		DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_MODULE)
		SUB_MODULE_IMPORT,
		SUB_MODULE_EXPORT, //Exports a package
		SUB_MODULE_EXPOSE, //Exposes a function or data
		

		DEFINE_SUBTYPES_END

		//DEFINE_SUBTYPES_BEGIN(KW_RETURN)
		//DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_COMPARE)
		SUB_CMP_EQUALS,
		SUB_CMP_NOTEQUALS,
		SUB_CMP_LESSTHAN,
		SUB_CMP_LESSTHAN_OR_EQUALTO,
		SUB_CMP_MORETHAN,
		SUB_CMP_MORETHAN_OR_EQUALTO,
		SUB_CMP_IDK
		DEFINE_SUBTYPES_END

#pragma endregion

	enum EValueIdentity : u8 {
		IDENTITY_NONE,
		//Raw numbers (0, 1, 2, ect.)
		IDENTITY_INTLITERAL,
		//Real values (3.141592653589f, 67.6767f, ect.)
		IDENTITY_DECIMALLITERAL,
		//Raw strings ("raw string", "tung tung")
		IDENTITY_STRINGLITERAL,
		//True or false
		IDENTITY_BOOLLITERAL,
		//Uses another variable, a member of a variable, or a function call (with the subtypes being the subtypes of the use instruction)
		IDENTITY_USE,
		//Uses a math expression maybe
		IDENTITY_EXPRESSION,
		//Uses a variable (can be members of a struct or class
		IDENTITY_VARIABLE,
		IDENTITY_FUNCTIONCALL,
	};


	struct CKeyword;
	using keywords_t = vector<CKeyword>;

	struct CValueIdentity {
		u8 identity = IDENTITY_NONE;
		any value = nullptr;

		CValueIdentity() {}
		CValueIdentity(const string& p_Value) {
			if (p_Value[0] == '\'') {
				identity = IDENTITY_INTLITERAL;
			}
			else {
				if (isdigit(p_Value[0])) {
					if (p_Value.contains('.'))
						identity == IDENTITY_FLOATLITERAL;
					else
						identity = IDENTITY_INTLITERAL;
				}

				else if (p_Value == "true" || p_Value == "false")
					identity = IDENTITY_BOOLLITERAL;
			}
		}
		//static bool VariableIdentityFitsType(EVariableIdentity p_Identity, EVariableType p_Type);
	};


	struct CKeyword {
		EKeyword m_Type = KW_DEFINE;
		u8 m_SubType = 0;
		//keywords_t m_Children = keywords_t();
		/*
		union {
			u8 data[256 - 2];
		} m_Values;
		*/
		vector<any> m_Values;
		bool Fits(EKeyword p_Inst, u8 p_ST) {
			return (m_Type == p_Inst && m_SubType == p_ST);
		}
	};

	

	namespace parse {
		//User defined data (#define ...)
		enum EDefinitionType : u8 {
			DEFINITION_TYPE = 0,
			DEFINITION_EXPR,
			DEFINITION_VALUE,
		};
		struct CUserDefinition {
			EDefinitionType type;
			string name;
			CValueIdentity identity;
		};
		


#pragma region Variable Definitions
		
		enum EVariableType : u8 {
			VARIABLE_VOID,
			//VARIABLE_BYTE, //1 byte
			VARIABLE_CHAR,
			//VARIABLE_SHORT, //2 bytes
			VARIABLE_INT, //4 bytes
			//VARIABLE_LONG, //8 bytes
			VARIABLE_FLOAT,
			VARIABLE_DOUBLE,
			VARIABLE_BASICCOUNT, //Count of all basic types

			VARIABLE_STRUCT,
			//VARIABLE_POINTER, //8 bytes 
			VARIABLE_REALCOUNT, //Count of all types
		};
		//Extra metadata for variables that can apply to all types
		struct CMetadata {
			u8 isSigned : 2 = 0; //0 - cannot be unsigned or signed, 1 - Yes, 2 - No, 3 - Undefined behavior
			u8 refType : 2 = 0; //0 - Literal, 1 - Reference, 2 - Pointer, 3 - Array (but arrays are same as a pointer???)
			u8 shortLong : 2 = 0; //0 - Cannot be short or long, 1 - Short, 2 - Long, 3 - Undefined behavior
			u8 initFromFunction : 1 = 0; //0 - Doesn't, 1 - Does,
			u8 __unused : 1 = 0;
		};
		static_assert(sizeof(CMetadata) == 1, "CMetadata's size is not a byte long!");

		extern const char* VARIABLE_DEFINITIONS[VARIABLE_BASICCOUNT];
		extern bool NameMatchesBasicType(string& n, EVariableType* o = nullptr);
		/// <summary>
		/// 
		/// </summary>
		/// <param name="p_TypeName"></param>
		/// <param name="p_OutType"></param>
		/// <returns>
		/// 0 - No type
		/// 1 - Basic type
		/// 2 - User defined type
		/// </returns>
		extern u8 GetTypeFromString(string& p_TypeName, void* p_OutType);

#pragma endregion

		enum EScopeOrigin : u8 {
			SCOPE_GLOBAL = 0,
			SCOPE_NAMESPACE,
			SCOPE_FUNCTION,
			SCOPE_CLASS,
			SCOPE_EXPRESSION
		};

		class CScope {
			EScopeOrigin origin = SCOPE_GLOBAL;
			EScopeOrigin basedOrigin = SCOPE_GLOBAL;
		};

		struct CHypoVariable {
			string name = "none";
			EVariableType type = VARIABLE_VOID;
			CMetadata metadata = CMetadata();
			CValueIdentity value;
			//any value = 0;
			//EVariableIdentity identity = IDENTITY_INTLITERAL;
			CScope scope = CScope();
			runtime::ERegIndex regIndex = runtime::REGISTER_PROGINDEX;
			CHypoVariable() {

			}
			CHypoVariable(string_view p_Name, EVariableType p_Type, CMetadata p_Metadata = CMetadata(), CValueIdentity p_Value = CValueIdentity()) {
				name = p_Name;
				type = p_Type;
				metadata = p_Metadata;
				value = p_Value;
			}
			CHypoVariable(string_view p_Name, string& p_Value, EVariableType& p_ExpectedType, CMetadata& p_GotMD) {
				name = p_Name;

				if (isdigit(p_Value[0])) {

					if (p_Value.contains('.')) {
						if (p_Value.contains('f')) {
							type = VARIABLE_FLOAT;
							value.identity = IDENTITY_DECIMALLITERAL;
							value.value = std::stof(p_Value);
						}
						else {
							type = VARIABLE_DOUBLE;
							value.identity = IDENTITY_DECIMALLITERAL;
							value.value = std::stod(p_Value);
						}
					}
					else {
						type = VARIABLE_INT;
						value.identity = IDENTITY_INTLITERAL;
						value.value = std::stoi(p_Value);
					}
				}
				else if (p_Value[0] == '\"') {
					type = VARIABLE_CHAR;
					metadata.refType = 2;
					value = p_Value.substr(1, p_Value.length() - 2); //go from "string" -> string
					return;
				}

				//TODO - Make a better system to support recursion example: (1 + (2 / 3) + ((1) + 2))
				//Check if we are calling a function
				size_t leftParent = p_Value.find('(');
				if (leftParent != std::string::npos) {
					size_t rightParent = p_Value.find_last_of(')');
					if (std::isalpha(p_Value[leftParent - 1])) {
						//Function call!
						type = p_ExpectedType;
						metadata = p_GotMD;
						value.identity = IDENTITY_FUNCTIONCALL;
						value.value = p_Value.substr(0, leftParent);
						return;
					}
					
				}

				
				
			}
		};


		class CCompError : public std::runtime_error {
		public:
			CCompError(const char* m) : std::runtime_error(m) {}
			template<typename ...Args>
			CCompError(std::format_string<Args...> p_Format, Args&&... p_Args) : std::runtime_error(std::format(p_Format, p_Args...)) {}
		};

		class CKey_Base;
		class CLexiler;

		class CKey_Base {
		protected:
			template<typename ...Args>
			void AssertCondition(bool p_Condition, std::format_string<Args...> p_Format, Args&&... p_Arguments) {
				if (p_Condition)
					return;
				throw CCompError(p_Format, p_Arguments...);
			}

			void _expectArgs(size_t count, size_t got) {
				if (count != got) {
					throw CCompError("Expected ({}) values, got ({}) instead.", count, got);
				}
			}
			void _minimumArgs(size_t p_Min, size_t p_Got) {
				if (p_Got < p_Min) {
					throw CCompError("Expected atleast ({}) values, got ({}) instead.", p_Min, p_Got);
				}
			}

		public:

			CLexiler *m_Parent = nullptr;

			enum ELineMode : u8 {
				LINE_PREVIOUS = 0,
				LINE_CURRENT, //???
				LINE_REST,
				LINE_ALL,
			};

			struct {
				ELineMode line : 3 = LINE_ALL;
				bool hasSubTypes : 3 = true;
				u8 __unused : 2 = 0xff;
			} m_Settings;


			//virtual bool Compare(const string&) = 0;
			virtual keywords_t Parse(vector<string>&, size_t) = 0;
		};
		class CKey_Word : public CKey_Base {
		public:
			const char* m_Word = nullptr;
			
			bool Compare(const string& p_Expression) {
				return (p_Expression == m_Word);
			}
			
		};
		class CKey_Letter : public CKey_Base {
		public:
			char m_Letter = '\0';
			bool Compare(const char& p_Letter) {
				return (p_Letter == m_Letter);
			}
		};

		class CLexiler {
		public:
			vector<CKey_Word*> m_AllWords;
			vector<CKey_Letter*> m_AllLetters;
			vector<CUserDefinition> m_UserDefs;
			keywords_t m_ParsedData;

			CLexiler();

			void ParseString(string p_String) {
				p_String.erase(std::remove(p_String.begin(), p_String.end(), '\n'), p_String.cend());
				p_String.erase(std::remove(p_String.begin(), p_String.end(), '\t'), p_String.cend());
				size_t i = 0;
				auto getUpToSpace = [&]() -> string {
					static size_t lastExpr = 0;
					string ret = p_String.substr(lastExpr, (i - lastExpr));
					lastExpr = i + 1;
					return ret;
					};
				/*
				auto getWholeLine = [&]() -> string {
					while (p_String[i] != ';')
						i++;
					static size_t lastLineEnd = 0;
					string ret = p_String.substr(lastLineEnd, (i - lastLineEnd));
					lastLineEnd = i + 1;
					return ret;
					};
				*/
				auto getRestOfLine = [&](size_t p_Current) -> string {
					//In the case where I is already pointing to a ';' character, nothing will happen.
					while (p_String[i] != ';')
						i++;
					string ret = p_String.substr(p_Current, (i - p_Current));
				};
				auto getUpToCurrent = [&]() -> string {
					static size_t lastCurrent = 0;
					string ret = p_String.substr(lastCurrent, (i - lastCurrent));
					lastCurrent = i + 1;
					return ret;
				};
				auto parseExpression = [&, this](string& expression) -> vector<string> {
					vector<string> keywords;
					//module import std.io

					//turns into

					//module, import, std.io

					//then we switch the keywords
					size_t lastJ = 0;
					bool inTerritory = false;
					size_t territoryIndex = 0;
					
					for (size_t j = 0; j < expression.length();j++) {
						switch (expression[j]) {
						case ' ': {
							if (inTerritory)
								break;
							string toAdd = expression.substr(lastJ, (j - lastJ));
							if (!toAdd.empty())
								keywords.push_back(toAdd);
							lastJ = j + 1;
						}	break;

						case '(':
							territoryIndex = j;
							inTerritory = true;
							break;

						case ')': {
							inTerritory = false;
						}	break;

						case '{':
							territoryIndex = j;
							inTerritory = true;
							break;

						case '}':
							inTerritory = false;
							lastJ = j + 1;
							break;
						}
						//HACK!
						if (j == expression.length() - 1) {
							string toAdd = expression.substr(lastJ);
							if (!toAdd.empty())
								keywords.push_back(toAdd);
						}
					}
					//If there are no spaces in the line, then we only have 1 keyword. "return;"
					if (expression.empty()) {
						keywords.push_back(expression);
					}
					return keywords;
				};
				auto parseKeywords = [&, this](vector<string>& keywords) -> void {
					size_t j = 0;
					keywords_t ret;
					for (j = 0; j < keywords.size();j++) {
						const string& str = keywords[j];
						for (CKey_Word*& k : m_AllWords) {
							if (k->Compare(str)) {
								ret = k->Parse(keywords, j);
								break;
							}
						}
					}

					//No keys from words? Look for letters now.
					if (ret.empty()) {
						//std::println("Hello World!");
						//            ^
						for (size_t stringI = 0; i < keywords.size();stringI++) {
							string& str = keywords[stringI];
							for (j = 0; j < str.length();j++) {
								char cur = str[j];
								for (CKey_Letter*& l : m_AllLetters) {
									if (l->Compare(cur)) {
										ret = l->Parse(keywords, stringI); //Get the whole line
										break;
									}
								}
							}
						}
						//Still empty? No keys from letters? Maybe it's user defined, or UNDEFINED!
						if (ret.empty()) {
							if (keywords.size() == 1) {
								throw CCompError("Unknown keyword! ({})", keywords[0]);
							}
							else if (keywords.size() <= 0) {
								throw CCompError("No keywords! (how can this happen?)");
							}
							//var = value;
							else if (keywords.size() == 3) {
								string& name = keywords[0];
								string& value = keywords[2];
								std::println("Got \"equals\" operand! {} = {}", name, value);
								m_ParsedData.push_back(CKeyword{ .m_Type = KW_OPERATION, .m_SubType = SUB_OP_EQUALS, .m_Values = {name, IdentifyExpression(value), value}});
								return;
							}
							//Check for variable definitions
							//int max = 0;
							//^^^
							//If we got keys parsed, false is BAD!
							EVariableType outType = VARIABLE_VOID;
							CMetadata outMD = CMetadata();
							bool isSigned = true;
							u8 varTypeIndex = 0;
							if (keywords[0] == "unsigned" || keywords[0] == "signed") {
								isSigned = (keywords[0] == "signed");
								varTypeIndex = 1;

							}
							
							string type = keywords[varTypeIndex];
							if (type[type.length() - 1] == '&') {
								outMD.refType = 1;
								type = type.substr(0, type.length() - 1);
							}
							else if (type[type.length() - 1] == '*') {
								outMD.refType = 2;
								type = type.substr(0, type.length() - 1);
							}
							string& name = keywords[varTypeIndex + 1];
							//CHypoVariable varToAdd(name, VARIABLE_VOID);
							bool isVar = NameMatchesBasicType(type, &outType);
							if (!isVar) {
								for (CUserDefinition& d : m_UserDefs) {
									if (d.type != DEFINITION_TYPE)
										continue;
									if (d.name == type) {
										type = d.identity.value;
										isVar = true;
										break;
									}
								}
							}
							
							if (isVar) {

								bool hasDefaultValue = false;
								bool isFunc = false;
								if (keywords[varTypeIndex + 2] == "=") {
									hasDefaultValue = true;

								}
								else {
									//If we don't have a default value, we can either be:
									//An unset default variable
									//	OR
									//A function

									//So check for them!

									if (name.contains("(")) {
										//std::println("Got an empty function definition for function ({})!", name);
										throw CCompError("Empty function definitions are not supported! (yet)");
										isFunc = true;
									}
									else
										throw CCompError("Variable with no value is set!");
									//std::println("[Warning] Variable with no value is set! Defaulting to 0...");
								}
								string& value = keywords[varTypeIndex + 3];
								if (!isFunc) {
									std::println("Got a variable definition! ({} {} = {};)", type, name, value);
								}
								//I just fucked this up! I didn't look at the result keyword! I assumed it would be a variable from the code 2 lines ago. SMH.
								CHypoVariable toAdd(name, value, outType, outMD);
								
								m_ParsedData.push_back(CKeyword{ .m_Type = KW_DEFINE, .m_SubType = (isFunc ? SUB_DEFINE_FUNCTION : SUB_DEFINE_VARIABLE), .m_Values = {toAdd} });
								return;
								//break;
							}
							else
								throw CCompError("Failed to find a valid keyword or definition from ({})!, maybe it is undefined?", keywords[0]);

						}
						else {
							m_ParsedData.insert(m_ParsedData.end(), ret.begin(), ret.end());
							return;
							//break;
						}
					}
					else { //Found it! Now insert it
						m_ParsedData.insert(m_ParsedData.end(), ret.begin(), ret.end());
						return;
						//break;
					}
				};

				bool inTerritory = false;
				try {
					for (i = 0; i < p_String.length();i++) {
						char& cur = p_String[i];
						switch (cur) {
						case ';': {//End of expression
							string expression = getUpToCurrent();
							vector<string> keywords = parseExpression(expression);
							parseKeywords(keywords);
						}	break;

						case '{': {
							string expression = getUpToCurrent();
							vector<string> keywords = parseExpression(expression);
							switch (keywords.size()) {
							case 1: {//If statements, or any '{' expression with a keyword before the '{'
								size_t leftParenthIndex = keywords[0].find_first_of('(');
								if (leftParenthIndex != std::string::npos) { //We have a function call like statement? (if(), switch())
									const char* names[] = {
										"if",
										"switch",
									};
									constexpr u8 namesSize = 2;
									u8 i = 0;
									string leftOperand = keywords[0].substr(0, leftParenthIndex);
									string params = keywords[0].substr(leftParenthIndex + 1, keywords[0].length() - leftParenthIndex + 1);
									vector<string> callKeywords = parseExpression(params);
									for (;i < namesSize;i++) {
										if (leftOperand == names[i]) {
											break;
										}
									}
									switch (i) {
									case 0: //If statement
										//m_ParsedData.push_back(CKeyword{ .m_Instruction = KW_USE, .m_SubType = SUB_USE_VARIABLE, .m_Values});
										m_ParsedData.push_back(CKeyword{ .m_Type = KW_OPERATION, .m_SubType = SUB_OP_CMP});
										//We are using a variable on the left side
										if (isalpha(callKeywords[0][0])) {
											m_ParsedData.push_back(CKeyword{ .m_Type = KW_USE, .m_SubType = SUB_USE_VARIABLE, .m_Values = {callKeywords[0]} });
										}
										else {
											m_ParsedData.push_back(CKeyword{ .m_Type = KW_RAWEXPRESSION, .m_SubType = IDENTITY_INTLITERAL, .m_Values = {callKeywords[0]} });
										}
										const char* comparisonStrings[]{
											"==",
											"!=",
											"<",
											"<=",
											">",
											">=",

										};
										constexpr u8 comparisonCount = 6;
										for (u8 j = 0; j < comparisonCount;j++) {
											if (callKeywords[1] == comparisonStrings[j]) {
												m_ParsedData.push_back(CKeyword{ .m_Type = KW_COMPARE, .m_SubType = j });
												break;
											}
										}
										if (isalpha(callKeywords[2][0])) {
											m_ParsedData.push_back(CKeyword{ .m_Type = KW_USE, .m_SubType = SUB_USE_VARIABLE, .m_Values = {callKeywords[2]} });
										}
										else {
											m_ParsedData.push_back(CKeyword{ .m_Type = KW_RAWEXPRESSION, .m_SubType = IDENTITY_INTLITERAL, .m_Values = {callKeywords[2]} });
										}
										break;
										
									}
									
									break;
								}

							}	break;

							case 2: {//Function definition size (*int* *main()* {)
								//Functions are defined somewhere else, so leave this empty for now
								string& funcTypeString = keywords[0];
								EVariableType funcType = VARIABLE_VOID;

								string funcName = keywords[1];
								size_t leftParenthIndex = funcName.find('(');
								string paramsString = funcName.substr(leftParenthIndex);
								funcName = funcName.substr(0, leftParenthIndex);
								if (!NameMatchesBasicType(funcTypeString, &funcType)) {
									throw CCompError("Failed to find a valid type for function ({})!", funcName);
								}

								//vector<>
								for (size_t j = 0; j < paramsString.length();j++) {
									//TODO - implement arguments/parameters
								}
								vector<any> data = { funcType, funcName };
								m_ParsedData.push_back(CKeyword{ .m_Type = KW_DEFINE, .m_SubType = SUB_DEFINE_FUNCTION, .m_Values = data });
							}	break;

							default:
								throw CCompError("Expected an expression");

								break;
							}

							m_ParsedData.push_back(CKeyword{ .m_Type = KW_EXPRESSION, .m_SubType = SUB_EXPRESSION_BEGIN });


						}	break;

						case '/':
							//throw CCompError("Implement me!");
							if (++i < p_String.length() && p_String[i] == '/') {
								while (i < p_String.length() && p_String[i] != 0x0A) {
									i++; //This will result in an infinite loop, as new lines are actually identifiers, and we deleted them... SMH
								}
								i++; //Skip windows new line char
							}
							break;

						case 0x0A:
							i++; //skip the 0x0D (we already skipped this current)
							break;
						case '}': //Skip this for now.
							//i++;
							break;
						}


					}
				}
				catch (CCompError e) {
					std::println("A compiler error occured. (string offset {}, error {})", i, e.what());
				}
			}
			void Export(fs::path p_Path) {
				std::ofstream out(p_Path, std::ios::binary);
				if (!out.is_open()) {
					return;
				}
				for (CKeyword& k : m_ParsedData) {
					out << k.m_Type;
					out << k.m_SubType;
					for (any& value : k.m_Values) {
						if (value.type() == typeid(string)) {
							out << any_cast<string>(value);
						}
						else if (value.type() == typeid(string&)) {
							out << any_cast<string&>(value);
						}
						else if (value.type() == typeid(EVariableType)) {
							out << any_cast<EVariableType>(value);
						}
						else if (value.type() == typeid(EValueIdentity)) {
							out << any_cast<EValueIdentity>(value);
						}
						else if (value.type() == typeid(u8)) {
							out << any_cast<u8>(value);
						}
						else if (value.type() == typeid(vector<CHypoVariable>)) {
							vector<CHypoVariable> lol = any_cast<vector<CHypoVariable>>(value);
							for (CHypoVariable& h : lol) {
								out << h.type;
								//out << reinterpret_cast<u8*>(&h.metadata);
								
							}
						}
					}
				}
			}
			void Import(fs::path p_Path) {

			}
		};
	}
}