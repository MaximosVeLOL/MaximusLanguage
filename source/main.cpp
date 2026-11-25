#include <lexiler.hpp>
#include <compiler.hpp>
#include <runtime.hpp>

const char* testProg = 
"module import std.io;\n"
"int main() {\n"
"	std::println(\"Hello World!\");\n"
"	return 0;\n"
"}";

int main() {
	lex::parse::CLexiler lex;
	lex.ParseString(testProg);
	runtime::fs::CProgram program = compiler::Compile(lex.m_ParsedData);
	CRuntime runtime = CRuntime();
	runtime.Execute(program);

	return 0;
}