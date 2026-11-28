#pragma once

#include <lexiler.hpp>
#include <types.hpp>
#include <runtime.hpp>
#include <string_view>
#include <filesystem>
#include <fstream>

//#include <map>
using namespace runtime;
using namespace lex;
using namespace parse;

namespace stdfs = std::filesystem;

using std::string_view;

namespace compiler {

	//Are we in a function, if statement, try, or anything with an expression.
	enum ESpace : u8 {
		SPACE_NONE = 0,
		SPACE_FUNCTION,
	};


	file::CProgram Compile(lex::keywords_t p_Keywords, bool p_DebugBuild = false) {
		file::CProgram ret;
		vector<CBytecode> code;
		vector<file::CData> data;
		struct CArgument {
			EVariableType type;
			CMetadata metadata;
		};
		struct CFunction {
			EVariableType retType;
			string name;
			u64 offset;
			vector<CArgument> arguments;
		};
		vector<CFunction> functionData;
		auto tryGetFunction = [&](string_view p_Name, size_t* p_OutIndex = nullptr) -> CFunction& {
			for (CFunction& f : functionData) {
				if (f.name == p_Name) {
					//if(p_OutIndex)
					//	*p_OutIndex = 
					return f;
				}
			}
			throw CCompError("Failed to find function ({})!", p_Name);
			};

		ESpace curSpace = SPACE_NONE;

		size_t i = 0;
		auto tryGetNext = [&]() -> CKeyword& {
			if (i + 1 >= p_Keywords.size())
				throw std::out_of_range("Out of range gang");
			return p_Keywords[i + 1];
			};
		struct {
			vector<CHypoVariable> variables;

			void clear() {
				variables.clear();
			}
		} hypoSituation;








		for (; i < p_Keywords.size();i++) {
			CKeyword& kw = p_Keywords[i];
			switch (kw.m_Type) {
			case KW_DEFINE:
				//We should expect atleast this data: (type name)
				//For variables we need (value)
				//For functions we need (KW_EXPRESSION SUB_EXPRESSION_BEGIN), and the end subtype aswell.

				switch (kw.m_SubType) {
				case SUB_DEFINE_VARIABLE: {

				}	break;

				case SUB_DEFINE_FUNCTION: {
					functionData.push_back(CFunction{ .retType = any_cast<EVariableType>(kw.m_Values[0]), .name = any_cast<string>(kw.m_Values[1]), .offset = code.size() });
					CKeyword& next = tryGetNext();
					if (!next.Fits(KW_EXPRESSION, SUB_EXPRESSION_BEGIN)) {
						throw CCompError("Failed to find a beginning expression for function!");
						curSpace = SPACE_FUNCTION;
					}
					//TODO - Implement arguments
				} break;
			} 
			break; //KW_DEFINE

			case KW_USE: {
				//We atleast need this data: ()
				switch (kw.m_SubType) {
				case SUB_USE_VARIABLE:

					break;

				case SUB_USE_FUNCTION: {
					//We need this: [func name, argument vector]
					CFunction& f = tryGetFunction(any_cast<string>(kw.m_Values[0]));
					u8 argIndex = 0;
					for (CHypoVariable& var : any_cast<vector<CHypoVariable>>(kw.m_Values[1])) {
						switch (var.type) {
						case VARIABLE_VOID:

							break;

						case VARIABLE_CHAR:
							//If we are const char*
							if (var.metadata.refType == 2) {
								string value = any_cast<string>(var.value).c_str();
								//Include null terminator (that's why were using size())
								data.push_back(file::CData{ .data = reinterpret_cast<u8*>(value.data()), .length = value.size() });
								code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = (u64)(REGISTER_P0 + argIndex) }, COperand{ .identity = IDENTITY_ADDR, .value = (data.size() - 1) }));
							}
							break;
						}
						argIndex++;
					}

					code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_PROGINDEX }));
					code.push_back(CBytecode(INST_JAL, COperand{ .identity = IDENTITY_ADDR, .value = f.offset }));

				}	break; //SUB_USE_FUNCTION
				}
			} break; //KW_USE

			case KW_OPERATION:
				//All operations should go like this (output input input)
				//So in this situation:

				//byte max = 0;
				//max += 2;

				//It would be like this: (hypovariable, )


				switch (kw.m_SubType) {
				case SUB_OP_ADD: {

				} break;
				case SUB_OP_SUB: {

				} break;
				case SUB_OP_MUL: {

				} break;
				case SUB_OP_DIV: {

				} break;
				case SUB_OP_POW: {

				} break;
				case SUB_OP_SQRT: {

				} break;
				case SUB_OP_CMP: {

				} break;
				}
				break;

			case KW_EXPRESSION: {
				if (kw.m_SubType == SUB_EXPRESSION_BEGIN) {
					break;
				}

				curSpace = SPACE_NONE;
			}	break;

			case KW_MODULE: {
				switch (kw.m_SubType) {
				case SUB_MODULE_IMPORT: {
					string packageName = any_cast<string>(kw.m_Values[0]);
					vector<string> sub;
					size_t lastI = 0;
					for (size_t i = 0; i < packageName.length();i++) {
						if (packageName[i] != '.')
							continue;
						sub.push_back(packageName.substr(lastI, i - lastI));
						lastI = i + 1;
					}
					//If we are using a standard module, look for it in the std lib
					if (sub[0] == "std") {

					}
					//std::println("[Placeholder] Got a \"import\" keyword for module ({}), ignoring for now as it is unimplemented...", packageName);

				}	break;

				case SUB_MODULE_EXPORT:

					break;

				case SUB_MODULE_EXPOSE:

					break;

				}	break;

			case KW_RETURN:
				//Needs: (ret type, ret value)
				std::println("[Placeholder] Ignoring return value for now.");
				code.push_back(CBytecode(INST_JAL, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }));
				break;

			}	break;

			case KW_COMPARE:


				break;



			}
		}
		return ret;
	}
}