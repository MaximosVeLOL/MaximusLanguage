#pragma once

#include <types.hpp>
namespace runtime {
	enum EInstruction : u8 {
		INST_NOP = 0,
		INST_PUSH, //(register index, value or register index)
		INST_POP, //(register index)
		INST_JAL, //(address)
		//INST_JR, //(register index)
		INST_ADD, //(register output, value or register index, value or register index)
		INST_SUB, //ditto
		INST_MUL, //ditto
		INST_DIV, //ditto
		INST_POW, //ditto
		INST_SQRT, //ditto
		INST_CMPEQUAL, //(output register index, register index or value, register index or value)
		INST_COUNT,
	};
	enum EIdentity : u8 {
		IDENTITY_NONE,
		IDENTITY_RAW,
		IDENTITY_ADDR,
		IDENTITY_REGISTER,
	};

	struct COperand {
		EIdentity identity = IDENTITY_NONE;
		u64 value = 0;
	};

	constexpr u8 OPERAND_COUNT = 3;

	struct CBytecode {
		EInstruction instruction = INST_NOP;
		COperand operands[OPERAND_COUNT]{ COperand() };
		CBytecode() {}
		CBytecode(EInstruction p_Inst, COperand p_O1 = COperand(), COperand p_O2 = COperand(), COperand p_O3 = COperand()) {
			instruction = p_Inst;
			operands[0] = p_O1;
			operands[1] = p_O2;
			operands[2] = p_O3;
		}
	};

	namespace file {

		struct CData {
			u8* data = nullptr;
			u64 length = 0;
		};

		struct CProgram {
			//Data to be referenced by the program, like string literals.
			//CData* data = nullptr;
			//u64 dataTotalLength = 0;
			CBytecode* code = nullptr;
			u64 codeLength = 0;
			u64 entryPoint = 0;
		};
		struct CDebug {
			
		};
	}

	enum ERegIndex : u8 {
		//Generic registers for any value
		REGISTER_A0,
		REGISTER_A1,
		REGISTER_A2,
		REGISTER_A3,
		REGISTER_A4,
		REGISTER_A5,
		REGISTER_A6,
		REGISTER_A7,
		REGISTER_A8,
		REGISTER_A9,
		REGISTER_A10,
		REGISTER_A11,
		REGISTER_A12,
		REGISTER_A13,
		REGISTER_A14,
		REGISTER_A15,
		//Function variables

		
		//Argument variables
		REGISTER_P0,
		REGISTER_P1,
		REGISTER_P2,
		REGISTER_P3,
		REGISTER_P4,
		REGISTER_P5,
		//Core function related
		REGISTER_PROGINDEX, //Index of code (read only)
		REGISTER_FUNCADDR, //Address of the function call (the line of it plus 1)
		REGISTER_RETVALUE,

		REGISTER_AMOUNT,
	};

	class CRuntime {
	private:
		u64 m_Registers[REGISTER_AMOUNT] = { 0 };
		file::CProgram* m_Program = nullptr;
		u64* m_ProgramIndex = nullptr;

		[[nodiscard]] u64& GetProgramIndex() noexcept {
			return m_Registers[REGISTER_PROGINDEX];
		}

	public:
		[[nodiscard]] const u64 const* GetRegisters() noexcept {
			return const_cast<const u64 const*>(m_Registers);
		}
		[[nodiscard]] u64& GetRegister(ERegIndex p_Index) noexcept {
			return static_cast<u64&>(m_Registers[p_Index]);
		}

		void Execute(file::CProgram p_Program);

		CRuntime() {
			m_ProgramIndex = &m_Registers[REGISTER_PROGINDEX];
		}
	};
}