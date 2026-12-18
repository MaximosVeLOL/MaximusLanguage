#include <ml/lexiler.hpp>

ML_BEGIN

namespace compiler {
	namespace lex {
		void CLexiler::CBasicKey::assert(bool p_Cond, const char* p_Message) {
			if (p_Cond)
				return;
			throw std::exception(p_Message);
		}
		void CLexiler::CBasicKey::checkExprLengthEqual(u64 p_Expected, const char* p_Message) {
			assert(m_Parent->m_CurExpr.size() == p_Expected, p_Message);
		}




		constexpr CLexiler::CLexiler() {
			class WModule {

			};
			//return; return <val>;
			class WReturn : CWord {
			public:
				keys_t Parse(const u64& p_MyIndex) override {
					return { CKey("Return", nullptr, m_Parent->m_CurExpr[p_MyIndex + 1]) };
				}
			};
		}
	}
}

ML_END