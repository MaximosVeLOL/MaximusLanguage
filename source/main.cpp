#include <lexiler.hpp>
#include <compiler.hpp>
#include <runtime.hpp>

#include <chrono>
#include <iostream>

string readTextFile(fs::path p_Path) {
	std::ifstream input(p_Path);
	if (!input)
		return "INVALID";
	string ret;
	
	string line;
	
	while (std::getline(input, line)) {
		ret += line + "\n";
	}
	return ret;
}

int main(int argc, char** argv) {
	string file = readTextFile("C:/source/UnisonProg/implementation/unison/test.unison");
	if (file == "INVALID")
		return 1;

	lex::parse::CLexiler lex;
	try {
		lex.ParseString(file);
		runtime::file::CProgram program = compiler::Compile(lex.m_ParsedData);
		program.DebugLogProgram();
		CRuntime runtime = CRuntime();
		runtime.Execute(program);
	}
	catch (CCompError e) {
		std::println("An error occured whilst compiling. (error: {})", e.what());
		return 1;
	}


	return 0;
}