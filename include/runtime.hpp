#pragma once

#include <types.hpp>
#include <print> //For printing utilities
#include <vector>

namespace runtime {
	enum EInstruction : u8 {
		INST_NOP = 0,
		INST_PUSH, //(register index, value or register index)
		INST_POP, //(register index)
		INST_JMP, //(address)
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
	inline const char* EInstruction_TOSTRING[INST_COUNT] = {
		"NOP",
		"PUSH",
		"POP",
		"JMP",
		"ADD",
		"SUB",
		"MUL",
		"DIV",
		"POW",
		"SQRT",
		"CMPEQUAL",
	};
	enum EIdentity : u8 {
		IDENTITY_NONE,
		IDENTITY_RAW,
		IDENTITY_ADDR,
		IDENTITY_REGISTER,
		IDENTITY_DATAINDEX,
	};
	inline const char* EIdentity_TOSTRING[IDENTITY_REGISTER + 4] = {
		"#",
		"@",
		"$",
		"&"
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
			const u8* data = nullptr;
			u64 size = 0;
		};
		inline const char* ERegIndex_TOSTRING[] = {
			"A0",
			"A1",
			"A2",
			"A3",
			"A4",
			"A5",
			"A6",
			"A7",
			"A8",
			"A9",
			"A10",
			"A11",
			"A12",
			"A13",
			"A14",
			"A15",
			"P0",
			"P1",
			"P2",
			"P3",
			"P4",
			"P5",
			"PROGINDEX",
			"FUNCADDR",
			"RETVALUE",
		};
		struct CProgram {
			//Data to be referenced by the program, like string literals.
			//CData* data = nullptr;
			//u64 dataTotalLength = 0;
			CBytecode* code = nullptr;
			u64 codeLength = 0;
			u64 entryPoint = 0;
			std::vector<CData> data;

			void DebugLogProgram() {
				std::println("Program code: ");
				for (u64 i = 0; i < codeLength;i++) {
					CBytecode& cur = code[i];
					std::print("({})\t{} ", i, EInstruction_TOSTRING[cur.instruction]);
					for (u8 o = 0; o < OPERAND_COUNT;o++) {
						COperand& operand = cur.operands[o];
						if (operand.identity == IDENTITY_NONE)
							break;
						if(operand.identity == IDENTITY_REGISTER)
							std::print("{}{} ", EIdentity_TOSTRING[operand.identity - 1], ERegIndex_TOSTRING[operand.value]);
						else 
							std::print("{}{} ", EIdentity_TOSTRING[operand.identity - 1], operand.value);
					}
					std::println();

				}
			}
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

		std::vector<u64> m_Breakpoints = {6};

		void Execute(file::CProgram p_Program);

		void DebugLog() {
			std::println("RUNTIME DEBUG LOG:");
			for (u8 i = 0; i < REGISTER_AMOUNT;i++) {
				std::println("\t({}) : {}", file::ERegIndex_TOSTRING[i], m_Registers[i]);
			}
		}

		void CheckForBreakpoints() {
			for (u64& bp : m_Breakpoints) {
				if (*m_ProgramIndex == bp) {
					std::println("Reached breakpoint at {}!", bp);
					DebugLog();
					break;
				}
			}
		}

		CRuntime() {
			m_ProgramIndex = &m_Registers[REGISTER_PROGINDEX];
		}


	};
}