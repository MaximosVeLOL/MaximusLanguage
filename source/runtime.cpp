#include <runtime.hpp>
#include <functional>
#include <print>
#include <stdexcept>

namespace runtime {
	class CRuntimeError : public std::runtime_error {
	public:
		CRuntimeError(const char* m) : std::runtime_error(m) {}
		template<typename ...Args>
		CRuntimeError(std::format_string<Args...> p_Format, Args&&... p_Args) : std::runtime_error(std::format(p_Format, p_Args...)) {}
	};		

	namespace inst {
		void assert(bool p_Condition, const char* p_Message) {
			if (p_Condition)
				return;
			throw CRuntimeError("Condition failed! ({})", p_Message);
		}
		constexpr ERegIndex asRegIndex(u64 p_Value) {
			return static_cast<ERegIndex>(p_Value);
		}

		using inst_t = std::function<void(CRuntime&, COperand*)>;
#define CREATE_INSTRUCTION [](CRuntime& p_Runtime, COperand* p_Operands) -> void
		inst_t INSTRUCTIONS[INST_COUNT] = {
			//NOP
			CREATE_INSTRUCTION {
				std::println("NOP called");
			},
			//PUSH
			CREATE_INSTRUCTION {
				COperand & targetRegister = p_Operands[0];
				COperand& inputValue = p_Operands[1];
				assert(targetRegister.identity == IDENTITY_REGISTER, "INST_PUSH: 1st operand is not a register!");
				switch (inputValue.identity) {
				case IDENTITY_NONE:

					break;

				case IDENTITY_RAW:
					p_Runtime.GetRegister(asRegIndex(targetRegister.value)) = inputValue.value;
				break;

				case IDENTITY_ADDR:

					break;

				case IDENTITY_REGISTER:

					break;
				}

			},
			//POP
			CREATE_INSTRUCTION {

			},
			//JAL
			CREATE_INSTRUCTION {
				COperand & offset = p_Operands[0];
				assert(offset.identity == IDENTITY_ADDR, "INST_JAL: Offset is not an address!");
				p_Runtime.GetRegister(REGISTER_PROGINDEX) = offset.value;
			},
			/*
			//JR
			CREATE_INSTRUCTION {
				COperand & offset = p_Operands[0];
				assert(offset.identity == IDENTITY_REGISTER, "INST_JAL: Offset is not an address!");
				p_Runtime.GetRegister(REGISTER_PROGINDEX) = offset.value;
			},
			*/
			//ADD
			CREATE_INSTRUCTION {

			}
		};
	}


	
	void CRuntime::Execute(file::CProgram p_Program) {
		m_Program = &p_Program;
		*m_ProgramIndex = m_Program->entryPoint;
		while (*m_ProgramIndex < m_Program->codeLength) {
			CBytecode& curBytecode = m_Program->code[*m_ProgramIndex];
			inst::INSTRUCTIONS[curBytecode.instruction](*this, curBytecode.operands);
			*m_ProgramIndex++;
		}
	}
}