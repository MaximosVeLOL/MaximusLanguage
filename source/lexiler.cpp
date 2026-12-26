#include <ml/lexiler.hpp>

ML_BEGIN

namespace compiler {
	namespace lex {
		const CIdentityDef IDENTITY_DEFS[] = {
	CIdentityDef("None",{}),
	CIdentityDef("Type",{ "Basic", "UserDef" }),
	CIdentityDef("Name",{}),
	//Of course, these are all literal, not parsed values.
	CIdentityDef("Value",{ "Int", "String", "Char", "Double", "Float", "Expr", "Variable", "Init", "Expr" }, [](CKey& p_Caller, string& p_Value) -> void {
				//Parse value here!
				const char& first = p_Value[0];
				//TODO - Add member values (struct.variable), array indexes, and address offsets.
				if (isdigit(first)) {
					if (p_Value.find('.') != std::string::npos) {
						if (p_Value[p_Value.length() - 1] == 'f') {
							p_Caller.m_Identity.m_DefSubIndex = 4;
							//Value is float
						}
						else {
							//Value is double
							p_Caller.m_Identity.m_DefSubIndex = 3;
						}
					}
					else {
						//Value is integer
						p_Caller.m_Identity.m_DefSubIndex = 0;
					}
				}
				else {
					if (first == '\"') {
						//Value is string
						p_Caller.m_Identity.m_DefSubIndex = 1;
					}
					else if (first == '\'') {
						//Value is char
						p_Caller.m_Identity.m_DefSubIndex = 2;
					}
					else {
						//Value is variable name
						p_Caller.m_Identity.m_DefSubIndex = 6;
					}
				}
			}),
			CIdentityDef("Params",{}),
			CIdentityDef("Return",{}),
			//No value, holds keys. Cannot export package with this, as it goes into the module section
			CIdentityDef("Export",{}),
			//Holds package name
			CIdentityDef("Module", {"Import", "Export"}),
			CIdentityDef("Token",{ "(", ")", "[", "]", "{", "}" }),
		};
		const u64 IDENTITIES_COUNT = sizeof(IDENTITY_DEFS);
		
		void CLexiler::CBasicIDR::assert(bool p_Cond, const char* p_Message) {
			if (p_Cond)
				return;
			throw std::exception(p_Message);
		}
		void CLexiler::CBasicIDR::checkExprLengthEqual(u64 p_Expected, const char* p_Message) {
			assert(m_Parent->m_CurExpr.size() == p_Expected, p_Message);
		}
		const expression_t& CLexiler::CBasicIDR::GetExpression() {
			return m_Parent->m_CurExpr;
		}
		void CLexiler::CBasicIDR::StopParse() {
			m_Parent->StopParse();
		}




		CLexiler::CLexiler() {
			//<> = required
			//[] = optional
			//() sub-type
			
			//module (export) <package name>
			//module (import) <package name>
			//This doesn't define exporting, as that is a separate keyword.
			class WModule : public CWord {
			public:
				WModule() {
					m_Word = "module";
				}
				CKey Parse(const u64& p_MyIndex) {
					const expression_t expr = GetExpression();
					assert(expr.size() == 3, "Expected 2 operands ((export, import), <package name>) when using the \"module\" keyword");
					const string& operation = expr[p_MyIndex + 1];
					const string& packageName = expr[p_MyIndex + 2];
					if (operation == "import") {

					}
					else if (operation == "export") {

					}
					else {
						showError("Expected \"import\" or \"export\", got \"{}\"", operation);
					}
				}
			};
			

			//return; return [val];
			class WReturn : public CWord {
			public:
				WReturn() {
					m_Word = "return";
				}
				CKey Parse(const u64& p_MyIndex) override {
					return CKey("Return", nullptr, m_Parent->m_CurExpr[p_MyIndex + 1]);
				}
			};
			m_IDR_AllWords.push_back(new WReturn());

			class WExport : public CWord {
			public:
				WExport() {
					m_Word = "export";
				}
				CKey Parse(const u64& p_MyIndex) override {
					return CKey("Export", nullptr, {});
				}
			};
			m_IDR_AllWords.push_back(new WExport());

			//define (type) <name> = <value>;
			//define (type) {
			//	<name> = <value>;
			//	...
			// }

			//define (value) {
			//	<type> <name> = <value>;
			// }

			class WDefine : public CWord {
			public:
				WDefine() {
					m_Word = "define";
				}
				CKey Parse(const u64& p_MyIndex) override {
					//TODO - Implement
					return CKey();
				}
			};

			//<type> <name> = <value>;
			//<type> <name>;
			//<type> <name> = {
			//	...
			//	...
			// };
			class WType : public CWord {
			public:
				WType() {
					//m_Word = nullptr;
				}
				string m_TypeAsString = "";
				bool m_IsBasicType = false;

				bool IsEqual(const char* p_Input) override {
					const char* BASIC_TYPES[] = {
						"void",
						"bool",
						"char",
						"int",
						"float",
						"double",
					};
					enum __local__EBasicType : u8 {
						TYPE_VOID,
						TYPE_BOOL,
						TYPE_CHAR,
						TYPE_INT,
						TYPE_FLOAT,
						TYPE_DOUBLE,
						TYPE_AMOUNT
					};

					
					u64 i = 0;
					for (; i < TYPE_AMOUNT;i++) {
						if (!strcmp(p_Input, BASIC_TYPES[i])) {
							m_TypeAsString = BASIC_TYPES[i];
							m_IsBasicType = true;
							return true;
						}
					}
					for (i = 0; i < m_Parent->m_UD_VariableDefinitions.size();i++) {
						const char*& cur = m_Parent->m_UD_VariableDefinitions[i].name;
						if (!strcmp(p_Input, cur)) {
							m_TypeAsString = cur;
							m_IsBasicType = false;
							return true;
						}
					}
				}

				CKey Parse(const u64& p_MyIndex) {
					expression_t expr = GetExpression();
					if (expr.size() < 2) {
						throw std::exception(__FUNCTION__);
					}
					//Variables are complicated:
					//They can range from this (and they can also not include an "= <value>;")
					//[trait1] [trait2] <type> <name> = <value>;
					//[trait1] <type> <name> = <value>;
					//<type> <name> = <value>;
					//We can simply determine if we have traits with p_MyIndex, as the traits go before the type

					enum class ERefType : u8 {
						None = 0,
						Pointer = 1,
						Array = 2,
						Reference = 3,
					};

					bool isSigned = true;
					ERefType refType = ERefType::None;
					
					const string& varName = expr[p_MyIndex + 1];
					for (u64 i = 0; i < p_MyIndex;i++) {
						//Parse trait here
					}



					CKey ret = CKey("Type", (m_IsBasicType ? "Basic" : "UserDef"), m_TypeAsString);
					ret.m_Next = new CKey("Name", nullptr, varName);
					//unsigned short int var = true;
					//p_MyIndex = 2
					//2 other words
					//total keywords = 6
					//account 1 for the name and do 2+1 for the count of traits & type
					//6 - (2 + 1) - 1 = 2
					//2 means we have a equals sign & value
					//1 means we have a function (also check for params)


					u64 dif = expr.size() - (p_MyIndex + 1 + 1);
					switch (dif) {
					//Define a variable, but not supported yet. Leaving this empty for now...
					case 0:

						break;

					//Function def (int main() {...})
					case 1: {
						//Type ->
						//	Name ->
						//		Params ->
						//			(Type, Name), ...

						size_t lParam = varName.find('(');
						if (lParam == std::string::npos) {
							showError("Failed to find ( in a function definition.");
						}
						//Make sure to skip existing right parameters
						size_t rParam = varName.find_last_of(')', lParam);
						string params = varName.substr(lParam + 1, rParam - (lParam + 2));
						//TODO - Move variable parsing to an easy function & parse parameters
						//I'm leaving this filled with the raw parameter string for now.
						ret.m_Next->m_Next = new CKey("Params", nullptr, params);

						string funcCode = expr[p_MyIndex + 2];
						if (funcCode[0] != '{' || funcCode[funcCode.length() - 1] != '}') {
							//showError("Expected function to be enclosed in \"{\" and \"}\"!");
							throw std::exception(__FUNCTION__);
						}
						//int main() {...}
						// 0    1    2
						funcCode = funcCode.substr(1, funcCode.length() - 2);
						expression_t funcExpr = m_Parent->CreateExpression(funcCode);
						keys_t funcKeys = m_Parent->ParseExpression(funcExpr);
						//I'm going to insert it here for now. Hopefully this doesn't backfire
						m_Parent->m_AllKeys.insert(m_Parent->m_AllKeys.end(), funcKeys.begin(), funcKeys.end());

					}	break;
					//Variable def with value (int var = 0;)
					case 2:
						//We already have the name & type, now get the value
						//= <value>;
						//We already have 2 operands, as this is literally the reason why are here
						ret.m_Next->m_Next = new CKey("Value", nullptr, expr[p_MyIndex + 2]);
						
						break;

					default:
						showError("Definition expected 1-2 operands, got {}", dif);
						throw std::exception(__FUNCTION__);
						break;
					}
					

				}
			};
			m_IDR_AllWords.push_back(new WType());



			for (CWord*& w : m_IDR_AllWords) {
				if (!w->m_Word) {
					std::println("Warning! A word is undefined!");
					//throw std::exception("Word is undefined!");
				}
				w->m_Parent = this;
			}
		}
	}
}

ML_END