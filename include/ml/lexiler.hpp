#pragma once


#include <ml/libapi.hpp>
#include <ml/types.hpp>
#include <functional>
#include <print>

ML_BEGIN

namespace compiler {
	namespace lex {

		struct CKey;

		struct CIdentityDef {
			using oncall_t = std::function<void(CKey& p_Caller, string& p_Value)>;
			const char* m_Name = nullptr;
			vector<const char*> m_Values = {};
			oncall_t m_OnCall = nullptr;
			/*constexpr*/ 
			CIdentityDef(const char* p_Name, const std::initializer_list<const char*> p_Elements, oncall_t p_OnCall = nullptr) {
				m_Name = p_Name;
				m_Values = p_Elements;
				m_OnCall = p_OnCall;
			}
		};
		extern const CIdentityDef IDENTITY_DEFS[];
		extern const u64 IDENTITIES_COUNT;

		struct CIdentity {
			u8 m_DefIndex = 0;
			u8 m_DefSubIndex = 0;
		};
		struct CKey {

			CIdentity m_Identity = {0, 0};
			string m_Value = "";

			CKey* m_Next = nullptr;

			void Print(const char* p_Increase = "") {
				const CIdentityDef& DEF = IDENTITY_DEFS[m_Identity.m_DefIndex];
				if (DEF.m_Values.size() > 0) {
					std::println("{}({}: {}) {}", p_Increase, DEF.m_Name, DEF.m_Values[m_Identity.m_DefSubIndex], m_Value);
				}
				else
					std::println("{}({}) {}", p_Increase, DEF.m_Name, m_Value);
				if (m_Next) {
					//std::println("->");
					size_t last = strlen(p_Increase);
					char* inc = new char[last + 2];
					std::memcpy(inc, p_Increase, last);
					inc[last] = '\t';
					inc[last + 1] = '\0';

					m_Next->Print(inc);
					delete[] inc;
				}
			}

			CKey() {}

			CKey(const char* p_Identity, const char* p_SubType, string p_Value, CKey* p_Next = nullptr) {
				u64 i = 0;
				bool gotIdentity = false;
				bool gotSubType = false;
				for (; i < IDENTITIES_COUNT;i++) {
					const CIdentityDef& cur = IDENTITY_DEFS[i];
					if (!strcmp(cur.m_Name, p_Identity)) {
						m_Identity.m_DefIndex = i;
						gotIdentity = true;
						if (!p_SubType) {
							break;
						}
						//We don't need to use i after this, so re-use it here!
						for (i = 0; i < cur.m_Values.size();i++) {
							if (!strcmp(cur.m_Values[i], p_SubType)) {
								m_Identity.m_DefSubIndex = i;
								if (cur.m_OnCall) {
									cur.m_OnCall(*this, p_Value);
								}
								gotSubType = true;
								break;
							}
						}
						break;
					}
				}
				if (!gotIdentity) {
					std::println("Failed to get identity ({})", p_Identity);
					throw std::exception();
				}
				//If we didn't get a subtype and we were given a name for the subtype
				//Fixes the bug of no given subtype
				if (!gotSubType && p_SubType) {
					std::println("Failed to get sub-type ({})", p_SubType);
					throw std::exception();
				}
				m_Value = p_Value;
				m_Next = p_Next;

			}
		};


		//Expression = unparsed string(s)
		using expression_t = vector<string>;
		
		//Key = parsed expression
		using keys_t = vector<CKey>;

		class CLexiler;

		class ML_API CLexiler {
		private:
			//UD = User defined

			struct CUD {};
			struct CUD_VariableType : CUD {
				const char* name = nullptr;
				string typeAsString = "";

				//define type u8 = unsigned char
				//name = u8
				//typeAsString = "unsigned char"
				CUD_VariableType(const char* p_Name, string p_TypeAsString) {
					name = p_Name;
					typeAsString = p_TypeAsString;
				}
			};

#pragma region IDR Defines
			//IDR = Identifier
			class CBasicIDR {
			protected:
				void assert(bool p_Cond, const char* p_Message);
				void checkExprLengthEqual(u64 p_Expected, const char* p_Message);
				const expression_t& GetExpression();
				template<typename ...Args>
				void showInfo(std::format_string<Args...> p_Format, Args&&... p_Args) {
					std::print("Info: ");
					std::println(p_Format, p_Args...);
				}

				template<typename ...Args>
				void showError(std::format_string<Args...> p_Format, Args&&... p_Args) {
					std::print("Error: ");
					std::println(p_Format, p_Args...);
					StopParse();
				}
				void StopParse();
			public:
				virtual bool IsEqual(const char* p_Input) = 0;
				virtual CKey Parse(const u64& p_MyIndex) { return CKey(); }
				CLexiler* m_Parent = nullptr;
			};

			class CWord : public CBasicIDR {
			public:
				const char* m_Word = nullptr;
				virtual bool IsEqual(const char* p_Input) override {
					return (!strcmp(m_Word, p_Input));
				}
			};
			class CLetter : public CBasicIDR {
			public:
				const char m_Letter = '\0';
				virtual bool IsEqual(const char* p_Input) override {
					return (*p_Input == m_Letter);
				}
			};
#pragma endregion
			vector<CWord*> m_IDR_AllWords;
			vector<CLetter*> m_IDR_AllLetters;

			string m_CurUnProcExpr;
			expression_t m_CurExpr;
			vector<CKey> m_AllKeys;

			bool m_CanParse = true;

			expression_t CreateExpression(const string& p_UnProcExpr) {
				expression_t ret;
				string _temp;
				char terminatorCode = 0;
				auto addToExpr = [&]() -> void {
					if (_temp == " " || _temp == "" || _temp.empty())
						return;
					ret.push_back(_temp);
					_temp.clear();
					};
				for (u64 i = 0; i < p_UnProcExpr.length();i++) {
					const char& cur = p_UnProcExpr[i];
					//Skip until we meet a terminating code, a corresponding char.
					if (cur == terminatorCode) {
						terminatorCode = 0;
						_temp += cur;
						addToExpr();
					}
					switch (cur) {
					case '{':
						terminatorCode = '}';
						addToExpr();
						break;

					case '(':
						terminatorCode = ')';
						addToExpr();
						break;

					case '[':
						terminatorCode = ']';
						addToExpr();
						break;
					case ' ':
						if (terminatorCode != 0)
							break;
						addToExpr();
						break;
					}

					_temp += cur;
				}
				return ret;
			}
			keys_t ParseExpression(const expression_t& p_Expression) {
				keys_t ret;
				CKey toAdd;
				CKey* output = &toAdd;
				u64 index = 0;
				for (const string& token : p_Expression) {
					if (token.length() == 1) {
						switch (token[0]) {
						case '(':
							*output = CKey("Token", "(", "");
							break;
						case ')':
							*output = CKey("Token", ")", "");
							break;
						case '[':
							*output = CKey("Token", "[", "");
							break;
						case ']':
							*output = CKey("Token", "]", "");
							break;
						case '{':
							*output = CKey("Token", "{", "");
							break;
						case '}':
							*output = CKey("Token", "}", "");
							break;
						}
						index++;
						continue;
					}
					for (CWord*& w : m_IDR_AllWords) {
						if (w->IsEqual(token.c_str())) {
							CKey input = w->Parse(index);
							*output = input;
							output = input.m_Next;
							break; //Skip checking all other words, as we already found one
						}
					}
					index++;
				}
				ret.push_back(toAdd);
				/*
				//If we have no identity
				if (toAdd.m_Identity.m_DefIndex == 0) {
					//There are many things this can be, but first check for variable definitions or function definitions
					//Variable definitions:
					//	<type> <name>;
					//	<type> <name> = <value>;

					//x == 2 keys = variable definition (no value)
					//x == 4 keys = variable definition (with value)

					//Function defintions:
					//	<type> <name>();
					
					//	<type> <name>() {
					//		...
					//	}

					//x == 2 keys = function definition
					//x >= 4 keys = function definition + function implementation
					const string& type = m_CurExpr[0];
					const string& name = m_CurExpr[1];
					toAdd = CKey("Type", "Basic", type);
					toAdd.m_Next = new CKey("Name", nullptr, name);
					if (m_CurExpr.size() >= 3) {
						if (m_CurExpr[2] == "=") {
							std::printf("Got function definition with value!");
							toAdd.m_Next = new CKey("Value", nullptr, m_CurExpr[3]);
						}
						else if (m_CurExpr[2] == "{") {
							//We are callable! AKA a function
							size_t paramIndex = name.find('(');
							if (paramIndex != std::string::npos) {
								string funcName = name.substr(0, paramIndex);
								toAdd.m_Value = funcName;
							}
							std::printf("Got function definition with value!");

						}
					}
				}
				*/
				return ret;
			}
		public:
			vector<CUD_VariableType> m_UD_VariableDefinitions;

			void BeginParse(const char* p_FileString, u64 p_Length) {
				char terminatorCode = 0;
				for (u64 i = 0; i < p_Length;i++) {
					const char& cur = p_FileString[i];
					if (terminatorCode != 0) {
						if (cur == terminatorCode)
							terminatorCode = 0;
					}
					m_CurUnProcExpr += cur;

					switch (cur) {
					case '{':
						terminatorCode = '}';
						break;

					case '(':

						terminatorCode = ')';
						break;

					case '[':
						terminatorCode = ']';
						break;
					case '}':
					case ';':
						if (terminatorCode != 0)
							break;
						m_CurExpr = CreateExpression(m_CurUnProcExpr);
						keys_t parsed = ParseExpression(m_CurExpr);
						m_AllKeys.insert(m_AllKeys.end(), parsed.begin(), parsed.end());
					}
				}
			}
			void Print() {
				for (CKey& k : m_AllKeys) {
					k.Print();
				}
			}

			void StopParse() {
				std::println("(" __FUNCTION__ ") Got the stop command, stopping...");
				throw std::exception("Stopping CLexiler");
			}

			CLexiler();

			friend class CBasicIDR;
			friend class CWord;
			friend class CLetter;
		};
	}
}

ML_END