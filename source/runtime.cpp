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
#define CREATE_MATH_INSTRUCTION(operation) \
CREATE_INSTRUCTION { \
		assert(p_Operands[0].identity == IDENTITY_REGISTER, "Expected a register output!"); \
		COperand& addVal = p_Operands[2]; \
		p_Runtime.GetRegister(asRegIndex(p_Operands[0].value)) = p_Runtime.GetRegister(asRegIndex(p_Operands[1].value)) + (addVal.identity == IDENTITY_RAW ? addVal.value : p_Runtime.GetRegister(asRegIndex(addVal.value))); \
		}
//END OF CREATE_MATH_INSTRUCTION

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
				u64& output = p_Runtime.GetRegister(asRegIndex(targetRegister.value));

				switch (inputValue.identity) {
				case IDENTITY_NONE:

					break;

				case IDENTITY_RAW:
					output = inputValue.value;
				break;

				case IDENTITY_ADDR:

					break;

				case IDENTITY_REGISTER:
					output = p_Runtime.GetRegister(asRegIndex(inputValue.value));

					break;
				}

			},
			//POP
			CREATE_INSTRUCTION {

			},
			//JMP
			CREATE_INSTRUCTION {
				COperand & offset = p_Operands[0];
				u64& progIndex = p_Runtime.GetRegister(REGISTER_PROGINDEX);
				//assert(offset.identity == IDENTITY_ADDR, "INST_JMP: Offset is not an address!");
				progIndex = (offset.identity == IDENTITY_ADDR ? offset.value : p_Runtime.GetRegister(asRegIndex(offset.value)) );
			},
			//ADD
			CREATE_MATH_INSTRUCTION(+),
			//SUB
			CREATE_MATH_INSTRUCTION(-),
			//MUL
			CREATE_MATH_INSTRUCTION(*),
			//DIV
			CREATE_MATH_INSTRUCTION(/),
			//POW
			CREATE_INSTRUCTION {

			},
			//SQRT
			CREATE_INSTRUCTION {

			},
			//CMP
			CREATE_INSTRUCTION {

			},
			
		};
	}


	
	void CRuntime::Execute(file::CProgram p_Program) {
		m_Program = &p_Program;
		u64& progIndex = GetProgramIndex();
		progIndex = p_Program.entryPoint;
		while (progIndex < m_Program->codeLength) {
			CBytecode& curBytecode = m_Program->code[*m_ProgramIndex];
			//We have to fix the bug that causes infinite loops from JAL
			inst::INSTRUCTIONS[curBytecode.instruction](*this, curBytecode.operands);
			progIndex++;
		}
		std::println("Exited with code {}", m_Registers[REGISTER_RETVALUE]);
	}
}