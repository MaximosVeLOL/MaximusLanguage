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


using std::string_view;
using std::bit_cast;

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
		auto getFunction = [&](string_view p_Name, size_t* p_OutIndex = nullptr) -> CFunction& {
			for (CFunction& f : functionData) {
				if (f.name == p_Name) {
					//if(p_OutIndex)
					//	*p_OutIndex = 
					return f;
				}
			}
			throw CCompError("Failed to find function ({})!", p_Name);
		};
		auto tryGetFunction = [&](string_view p_Name, size_t* p_OutIndex = nullptr) -> CFunction* {
			for (CFunction& f : functionData) {
				if (f.name == p_Name) {
					//if(p_OutIndex)
					//	*p_OutIndex = 
					return &f;
				}
			}
			return nullptr;
		};

		CFunction* curFunction = nullptr;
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
			CHypoVariable* tryGetVariable(string& p_Name) {
				for (CHypoVariable& var : variables) {
					if (var.name == p_Name)
						return &var;
				}
				return nullptr;
			}
			CHypoVariable& getVariable(string& p_Name) {
				for (CHypoVariable& var : variables) {
					if (var.name == p_Name)
						return var;
				}
				throw CCompError("Failed to find a variable by the name of ({})!", p_Name);
			}
		} hypoSituation;








		for (; i < p_Keywords.size();i++) {
			CKeyword& kw = p_Keywords[i];
			switch (kw.m_Type) {
			case KW_DEFINE: {
				//For variables we need (value)
				//For functions we need (KW_EXPRESSION SUB_EXPRESSION_BEGIN), and the end subtype aswell.

				


				switch (kw.m_SubType) {
				case SUB_DEFINE_VARIABLE: {

					CHypoVariable var = any_cast<CHypoVariable>(kw.m_Values[0]);
					var.regIndex = static_cast<ERegIndex>(REGISTER_A0 + hypoSituation.variables.size());
					hypoSituation.variables.push_back(var);
					u64 value = 67676767;
					bool customCode = false;

					//Needs: (CHypoVariable)
					if (var.metadata.initFromFunction) {
						string funcName = any_cast<string>(var.value);
						CFunction& func = getFunction(funcName);
						//TODO - Put arguments here & put function calling into one general function
						code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_PROGINDEX }));
						code.push_back(CBytecode(INST_JMP, COperand{ .identity = IDENTITY_ADDR, .value = func.offset }));
						code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = var.regIndex }, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_RETVALUE }));
						break;
					}
					

					switch (var.type) {
					case VARIABLE_VOID:
						throw CCompError("Cannot have a variable of type (void)!");
						break;
					case VARIABLE_CHAR: {
						//Widen it
						if (var.metadata.refType == 2) {
							std::println("Got a const char*, adding it to data!");
							string conv = any_cast<string>(var.value);
							data.push_back(file::CData{ .data = reinterpret_cast<const u8*>(conv.data()), .size = conv.size()});
							
							code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = var.regIndex }, COperand{ .identity = IDENTITY_DATAINDEX, .value = (ret.data.size() - 1) }));
							customCode = true;
							break;
						}
						value = static_cast<u64>(any_cast<char>(var.value));
					}	break;
					case VARIABLE_INT:
						//Widen it
						switch (var.metadata.shortLong) {
						case 0: //Normal
							value = static_cast<u64>(var.metadata.isSigned <= 1 ? any_cast<signed int>(var.value) : any_cast<unsigned int>(var.value));
							break;

						case 1: //Short 
							value = static_cast<u64>(var.metadata.isSigned <= 1 ? any_cast<signed short int>(var.value) : any_cast<unsigned short int>(var.value));
							break;

						case 2: //Long
							value = static_cast<u64>(var.metadata.isSigned <= 1 ? any_cast<s64>(var.value) : any_cast<u64>(var.value));
							break;
						}
						break;
					case VARIABLE_FLOAT: {
						//Bit cast float to an int then widen it
						int cast;
						switch (var.metadata.shortLong) {
						case 0: //Normal
							cast = bit_cast<int, float>((var.metadata.isSigned <= 1 ? any_cast<signed int>(var.value) : any_cast<unsigned int>(var.value)));
							value = static_cast<u64>(cast);
							break;

						case 1: //Short 
							throw CCompError("Short floats are unsupported (for now, as MSVC doesn't support them)");
							cast = bit_cast<int, float>((var.metadata.isSigned <= 1 ? any_cast<signed int>(var.value) : any_cast<unsigned int>(var.value)));
							value = static_cast<u64>(cast);
							break;

						case 2: //Long
							throw CCompError("Long floats are not supported!");
							break;
						}



					}	break;
					case VARIABLE_DOUBLE: {
						switch (var.metadata.shortLong) {
						case 0: //Normal
							value = bit_cast<u64, double>(any_cast<double>(var.value));
							break;

						case 1: //Short 
							throw CCompError("Short doubles are not supported!");
							break;

						case 2: //Long
							//64 bits vs 128 bits causes issues
							throw CCompError("Long doubles are unsupported! (for now)");

							break;

						}	break;

					}


					}

	
					if (customCode)
						break;
					code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = var.regIndex }, COperand{ .identity = IDENTITY_RAW, .value = value }));
				}	break;

				case SUB_DEFINE_FUNCTION: {
					//Needs: (func type, func name, arguments array (not implemented))
					string funcName = any_cast<string>(kw.m_Values[1]);
					//funcName = funcName.substr(0, funcName.length() - 2);
					functionData.push_back(CFunction{ .retType = any_cast<EVariableType>(kw.m_Values[0]), .name = funcName, .offset = code.size() });
					curFunction = &functionData.back();
					CKeyword& next = tryGetNext();
					if (!next.Fits(KW_EXPRESSION, SUB_EXPRESSION_BEGIN)) {
						throw CCompError("Failed to find a beginning expression for function!");
						curSpace = SPACE_FUNCTION;
					}
					//TODO - Implement arguments
				} break;
			} break; //KW_DEFINE

				case KW_USE: {
					//We atleast need this data: ()
					switch (kw.m_SubType) {
					case SUB_USE_VARIABLE:

						break;

					case SUB_USE_FUNCTION: {
						//We need this: [func name, argument vector]
						CFunction& f = getFunction(any_cast<string>(kw.m_Values[0]));
						u8 argIndex = 0;
						for (CHypoVariable& var : any_cast<vector<CHypoVariable>>(kw.m_Values[1])) {
							switch (var.type) {
							case VARIABLE_VOID:

								break;

							case VARIABLE_CHAR:
								//If we are const char*
								if (var.metadata.refType == 2) {
									string value = any_cast<string>(var.value).c_str();
									//Include null terminator (that's why we're using size())
									//TODO - Add all type -> u64 conversions into one general function
									data.push_back(file::CData{ .data = reinterpret_cast<u8*>(value.data()), .size = value.size() });
									code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = (u64)(REGISTER_P0 + argIndex) }, COperand{ .identity = IDENTITY_DATAINDEX, .value = (data.size() - 1) }));
								}
								break;
							}
							argIndex++;
						}

						code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_PROGINDEX }));
						code.push_back(CBytecode(INST_JMP, COperand{ .identity = IDENTITY_ADDR, .value = f.offset }));

					}	break; //SUB_USE_FUNCTION
					}
				} break; //KW_USE

				case KW_OPERATION: {

					//All operations should go like this (output input input)
					//So in this situation:

					//byte max = 0;
					//max += 2;

					//It would be like this: (name, values, ...)

					//And in this situation

					//int max = 0;
					//int othervar = 2;
					//max = othervar + 2;
					//It would be like this (name, CHypoVariable, value)

					if (kw.m_Values.size() < 2)
						throw CCompError("Expected (variable, values...) but got less than expected!");
					string outputVarName = any_cast<string>(kw.m_Values[0]);
					CHypoVariable& output = hypoSituation.getVariable(outputVarName);
					size_t addition = 0;

					if (kw.m_SubType == SUB_OP_EQUALS) {
						//Needs: (var name, [value, function, variable])
						string value = any_cast<string>(kw.m_Values[2]);
						COperand outOperand = COperand();
						switch (any_cast<EVariableIdentity>(kw.m_Values[1])) {
						case IDENTITY_INTLITERAL:
							//case IDENTITY_FLOATLITERAL:
							//case IDENTITY_STRINGLITERAL:
							outOperand = COperand{ .identity = IDENTITY_RAW, .value = std::stoull(value) };
							break;

						case IDENTITY_VARIABLE: {
							CHypoVariable& var = hypoSituation.getVariable(value);
							outOperand = COperand{ .identity = IDENTITY_REGISTER, .value = var.regIndex };
						}	break;

						case IDENTITY_FUNCTIONCALL:
							CFunction& func = getFunction(value.substr(0, value.length() - 2));
							//TODO - Add arguments
							//Setup return address
							code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_PROGINDEX }));
							code.push_back(CBytecode(INST_ADD, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }, COperand{ .identity = IDENTITY_RAW, .value = 1 })); //Offset the address by 1
							//Goto function
							code.push_back(CBytecode(INST_JMP, COperand{ .identity = IDENTITY_ADDR, .value = func.offset }));
							outOperand = COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_RETVALUE };
						}
						code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = output.regIndex }, outOperand));
						break;
					}
					//Parse values and convert to string
					for (size_t j = 1; j < kw.m_Values.size();j++) {
						string cur = any_cast<string>(kw.m_Values[j]);
						CHypoVariable* curAsVar = hypoSituation.tryGetVariable(cur);
						if (!curAsVar) { //We are not a variable, so add the value!
							if (cur[0] == '\"')
								throw CCompError("Expected a number, got \'\"\'");
							if (!isdigit(cur[0])) {
								if (cur == "true")
									addition += 1;
								else if (cur == "false")
									addition += 0;
								else
									throw CCompError("Expected a value, got ({})", cur);
							}
							if (cur.contains('.')) {
								throw CCompError("Decimal values are not supported! (yet)");
								if (cur[cur.length() - 1] = 'f') {

								}
								else {

								}
								break;
							}
							try {
								signed long long int value = std::stoll(cur);
								addition += value;
							}
							catch (std::exception e) {
								const char* what = e.what();
								throw CCompError("Failed to parse addition value! (error: {})", what);
							}
							break;
						}
					}


					EInstruction outInst = INST_NOP;
					switch (kw.m_SubType) {
					case SUB_OP_ADD: {
						outInst = INST_ADD;
					} break;
					case SUB_OP_SUB: {
						outInst = INST_SUB;
					} break;
					case SUB_OP_MUL: {
						outInst = INST_MUL;
					} break;
					case SUB_OP_DIV: {
						outInst = INST_DIV;
					} break;
					case SUB_OP_POW: {
						outInst = INST_POW;
					} break;
					case SUB_OP_SQRT: {
						outInst = INST_SQRT;
					} break;
					case SUB_OP_CMP: {

					} break;
					}

					code.push_back(CBytecode(outInst, COperand{ .identity = IDENTITY_REGISTER, .value = output.regIndex }, COperand{ .identity = IDENTITY_REGISTER, .value = output.regIndex }, COperand{ .identity = IDENTITY_RAW, .value = addition }));


				}	break;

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
					//Needs:	(identity, value as string)
					size_t retValue = 0;
					EVariableIdentity identity = any_cast<EVariableIdentity>(kw.m_Values[0]);
					string value = any_cast<string>(kw.m_Values[1]);
					switch (identity) {
					case IDENTITY_INTLITERAL: {
						code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_RETVALUE }, COperand{ .identity = IDENTITY_RAW, .value = (size_t)std::stoll(value) }));

					}	break;

					case IDENTITY_FLOATLITERAL:

						break;

					case IDENTITY_VARIABLE: {
						CHypoVariable& var = hypoSituation.getVariable(value);
						//TODO - Add type based int stuff here
						code.push_back(CBytecode(INST_PUSH, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_RETVALUE }, COperand{ .identity = IDENTITY_REGISTER, .value = var.regIndex }));
					}	break;
					}
					//std::println("[Placeholder] Ignoring return value for now.");
					//If we are main, we are not going to return
					if (curFunction->name != "main")
						code.push_back(CBytecode(INST_JMP, COperand{ .identity = IDENTITY_REGISTER, .value = REGISTER_FUNCADDR }));
					break;

				}	break;

				case KW_COMPARE:


					break;

				}

			}
		}
		CFunction* mainFunction = tryGetFunction("main");
		if (mainFunction) {
			ret.entryPoint = mainFunction->offset;
			if (mainFunction->retType != VARIABLE_INT) {
				throw CCompError("The main function does not return an int value!");
			}
		}
		ret.code = new CBytecode[code.size()];
		std::memcpy(ret.code, code.data(), code.size() * sizeof(CBytecode));
		ret.codeLength = code.size();

		return ret;
	}
}