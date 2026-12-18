#pragma once


#include <ml/libapi.hpp>
#include <ml/types.hpp>
#include <functional>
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
		const CIdentityDef IDENTITY_DEFS[] = {
			CIdentityDef("None",{}),
			CIdentityDef("Value",{ "Int", "String", "Char", "Double", "Float", "Expr" }, [](CKey& p_Caller, string& p_Value) -> void {
			}),
			CIdentityDef("Define",{ "Function", "Variable" }),
			CIdentityDef("Return",{}),
		};
		const u64 IDENTITIES_COUNT = sizeof(IDENTITY_DEFS);

		struct CIdentity {
			u8 m_DefIndex = 0;
			u8 m_DefSubIndex = 0;
		};
		struct CKey {

			CIdentity m_Identity;
			string m_Value;

			CKey* m_Next = nullptr;

			CKey(const char* p_Identity, const char* p_SubType, string p_Value, CKey* p_Next = nullptr) {
				for (u64 i = 0; i < IDENTITIES_COUNT;i++) {
					const CIdentityDef& cur = IDENTITY_DEFS[i];
					if (!strcmp(cur.m_Name, p_Identity)) {
						m_Identity.m_DefIndex = i;
						for (i = 0; i < cur.m_Values.size();i++) {
							if (!strcmp(cur.m_Values[i], p_SubType)) {
								m_Identity.m_DefSubIndex = i;
								break;
							}
						}
						break;
					}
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

		class CLexiler {
		private:
			class CBasicKey {
			protected:
				void assert(bool p_Cond, const char* p_Message);
				void checkExprLengthEqual(u64 p_Expected, const char* p_Message);
			public:
				virtual keys_t Parse(const u64& p_MyIndex) {}
				CLexiler* m_Parent = nullptr;
			};

			class CWord : public CBasicKey {
			public:
				const char* m_Word = nullptr;
				
			};
			class CLetter : public CBasicKey {
			public:
				const char m_Letter = '\0';
				virtual keys_t Parse(const u64& p_MyIndex) {}
			};

			string m_CurUnProcExpr;
			expression_t m_CurExpr;

			expression_t createExpression() {
				string _temp;
				for (u64 i = 0; i < m_CurUnProcExpr.length();i++) {
					const char& cur = m_CurUnProcExpr[i];
					if (cur == ' ') {
						m_CurExpr.push_back(_temp);
						_temp.clear();
					}

					_temp += cur;
				}
			}
			void parseExpression() {
				
			}
		public:
			void BeginParse(const char* p_FileString, u64 p_Length) {
				for (u64 i = 0; i < p_Length;i++) {
					const char& cur = p_FileString[i];
					if (cur == ';') {
						createExpression();
						parseExpression();
					}
					m_CurUnProcExpr += cur;
				}
			}

			constexpr CLexiler();
		};
	}
}

ML_END