#include <lexiler.hpp>
#include <compiler.hpp>
#include <runtime.hpp>

const char* testProg = 
"module import std.io;\n"
"int main() {\n"
"	std.println(\"Hello World!\");\n"
"	return 0;\n"
"}";

int main() {
	lex::parse::CLexiler lex;
	try {
		lex.ParseString(testProg);
		runtime::file::CProgram program = compiler::Compile(lex.m_ParsedData);
		CRuntime runtime = CRuntime();
		runtime.Execute(program);
	}
	catch (CCompError e) {
		std::println("An error occured whilst compiling. (error: {})", e.what());
		return 1;
	}


	return 0;
}