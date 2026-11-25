#pragma once

#include <types.hpp>
#include <vector>
#include <string>
#include <stdexcept>
#include <format>
#include <print>
#include <any>

using string = std::string;
template<typename T>
using vector = std::vector<T>;
using any = std::any;
using std::any_cast;


namespace lex {

	enum EKeyword : u8 {
		//Define variables, structures, functions, ect
		KW_DEFINE = 0,
		//Use the defines (use the variable's value, call a function, ect
		KW_USE = 1,
		//use an operator, AKA math functions, ==, =, 
		KW_OPERATION = 2,
		//Math expressions, (1 + 2)
		KW_EXPRESSION = 3,
		//Everything module related, like import export and public and private
		KW_MODULE,
		KW_RETURN,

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
		SUB_OP_POW

		DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_EXPRESSION)
		SUB_EXPRESSION_BEGIN = 0,
		SUB_EXPRESSION_END,
		DEFINE_SUBTYPES_END

		DEFINE_SUBTYPES_BEGIN(KW_MODULE)
		SUB_MODULE_IMPORT,
		SUB_MODULE_EXPORT,
		SUB_MODULE_PUBLIC,
		SUB_MODULE_PRIVATE,
		

		DEFINE_SUBTYPES_END

#pragma endregion


	struct CKeyword;
	using keywords_t = vector<CKeyword>;

	struct CKeyword {
		EKeyword m_Instruction = KW_DEFINE;
		u8 m_SubType = 0;
		//keywords_t m_Children = keywords_t();
		vector<any> m_Values;
	
		bool Fits(EKeyword p_Inst, u8 p_ST) {
			return (m_Instruction == p_Inst && m_SubType == p_ST);
		}
	};

	namespace parse {
		enum EVariableKeywordData : u8 {
			//Raw numbers (0, 1, 2, ect.)
			VARIABLEKW_INTLITERAL = 0,
			//Real values (3.141592653589f, 67.6767f, ect.)
			VARIABLEKW_FLOATLITERAL,
			//Raw strings ("raw string", "tung tung")
			VARIABLEKW_STRINGLITERAL,
			//Uses another variable, a member of a variable, or a function call (with the subtypes being the subtypes of the use instruction)
			VARIABLEKW_USE, 
			//Uses a math expression maybe
			VARIABLEKW_EXPRESSION,
		};

#pragma region Variable Definitions
		
		enum EVariableType : u8 {
			VARIABLE_VOID,
			VARIABLE_BYTE, //1 byte
			VARIABLE_CHAR,
			//VARIABLE_SHORT, //2 bytes
			VARIABLE_INT, //4 bytes
			//VARIABLE_LONG, //8 bytes
			VARIABLE_FLOAT,
			VARIABLE_DOUBLE,
			VARIABLE_GOODCOUNT, //Count of all basic types

			VARIABLE_STRUCT,
			//VARIABLE_POINTER, //8 bytes 
			VARIABLE_REALCOUNT, //Count of all types
		};
		struct CMetadata {
			u8 isSigned : 2 = 0; //0 - cannot be unsigned or signed, 1 - Yes, 2 - No, 3 - Undefined behavior
			u8 refType : 2 = 0; //0 - Literal, 1 - Reference, 2 - Pointer, 3 - Array (but arrays are same as a pointer???)
			u8 shortLong : 2 = 0; //0 - Cannot be short or long, 1 - Short, 2 - Long, 3 - Undefined behavior
			u8 __unused : 2 = 0;
		};

		struct CVariableDefinition {
			const char* name = nullptr;
			EVariableType type = VARIABLE_BYTE;
			CMetadata metadata = CMetadata();

			//size_t m_Value1 = 0;
			//size_t m_Value2 = 0;

			static bool InString(string& p_Name, EVariableType* p_OutType = nullptr);
		};

		extern const CVariableDefinition VARIABLE_DEFINITIONS[VARIABLE_GOODCOUNT];

#pragma endregion

		struct CHypoVariable {
			string name = "none";
			EVariableType type = VARIABLE_VOID;
			CMetadata metadata = CMetadata();
			any value = 0;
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
						case ' ':
							if (inTerritory)
								break;
							keywords.push_back(expression.substr(lastJ, (j - lastJ)));
							lastJ = j + 1;
							break;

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
							break;
						}
						//HACK!
						if (j == expression.length() - 1) {
							keywords.push_back(expression.substr(lastJ));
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
						for (const string& str : keywords) {
							for (j = 0; j < str.length();j++) {
								char cur = str[j];
								for (CKey_Letter*& l : m_AllLetters) {
									if (l->Compare(cur)) {
										l->Parse(keywords, j); //Get the whole line
									}
								}
							}
						}
						//Still empty? No keys from letters? Maybe it's user defined, or UNDEFINED!
						if (ret.empty()) {
							//Check for variable definitions
							//int max = 0;
							//^^^
							//If we got keys parsed, false is BAD!
							EVariableType outType = VARIABLE_VOID;

							//bool isSigned = true;
							u8 varTypeIndex = 0;
							if (keywords[0] == "unsigned" || keywords[0] == "signed") {
								//isSigned = (keywords[0] == "signed");
								varTypeIndex = 1;

							}
							string& type = keywords[varTypeIndex];
							string& name = keywords[varTypeIndex + 1];

							if (CVariableDefinition::InString(type, &outType)) {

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
										std::println("Got a function definition for function ({})!", name);

										isFunc = true;
									}
									else
										throw CCompError("Variable with no value is set!");
									//std::println("[Warning] Variable with no value is set! Defaulting to 0...");
								}
								vector<any> data = { outType, name };

								if (!isFunc) {
									std::println("Got a variable definition! ({} {} = {};)", keywords[varTypeIndex], keywords[varTypeIndex + 1], keywords[varTypeIndex + 2]);
									data.push_back(keywords[varTypeIndex + 2]);
								}

								m_ParsedData.push_back(CKeyword{ .m_Instruction = KW_DEFINE, .m_SubType = (isFunc ? SUB_DEFINE_FUNCTION : SUB_DEFINE_VARIABLE), .m_Values = data });
								return;
								//break;
							}
							else
								throw CCompError("Failed to find a valid keyword or definition from ({}!), maybe it is undefined?", keywords[0]);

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
							parseExpression(expression);
						}	break;

						case '{':
							if (inTerritory) {
								//Check if we are calling a function, defining a function, or simply using the ( for an expression
								if (keywords.size() == 0) { //function()
									string funcName = expression.substr(0, territoryIndex);
									string paramString = expression.substr(territoryIndex + 1, (j - (territoryIndex + 1)));
									vector<string> arguments;
									//This is very hacky, but it's original value wont be needed. So oh well!
									inTerritory = false;
									char territoryStarter = '\0';
									size_t lastI = 0;

									for (size_t i = 0; i < paramString.length();i++) {
										char c = paramString[i];
										switch (c) {
										case ',':
											if (inTerritory)
												break;
											arguments.push_back(paramString.substr(lastI, i - lastI));
											lastI = i + 1;

											break;
										case '\'':
										case '\"':
											//if(territoryStarter != '\0')
											//territoryStarter = '\"';

											inTerritory = !inTerritory;
											break;
										case '(':
											inTerritory = true;
											break;

										case ')':
											inTerritory = false;
											break;
										}
									}
									std::println("Going to call a function called {} with the arguments of {}", funcName, "todoreplaceme");
									vector<any> data = { funcName };
									vector<CHypoVariable> argVars;
									size_t argI = 0;
									for (string& arg : arguments) {
										CHypoVariable var = CHypoVariable{};
										if (arg[0] == '\"') {
											var.type = VARIABLE_CHAR; //const char*
											var.metadata.refType = 2;
										}
										else if (isdigit(arg[0])) {
											if (arg.contains('.')) {
												var.type = VARIABLE_FLOAT;
												//var.metadata.isSigned = 1;
											}
											else
												var.type = VARIABLE_INT;
										}
										argVars.push_back(var);
										argI++;
									}
									data.push_back(argVars);
									//values are [func name, argument vector]
									m_ParsedData.push_back(CKeyword{ .m_Instruction = KW_USE, .m_SubType = SUB_USE_FUNCTION, .m_Values = data });
								}
								else if (keywords.size() == 1) { //type name()
									//Functions are defined somewhere else, so leave this empty for now
								}
								else {
									//IDK
								}
							}
							inTerritory = false;
							keywords.clear();
						break;

						case '/':
							throw CCompError("Implement me!");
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
						}
					}
				}
				catch (CCompError e) {
					std::println("A compiler error occured. (string offset {}, error {})", i, e.what());
				}
			}

		};
	}
}