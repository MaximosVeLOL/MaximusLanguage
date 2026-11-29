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
	std::chrono::steady_clock c;
	std::chrono::steady_clock::time_point p = c.now();
	std::print("Hello world!\n");
	std::chrono::steady_clock::time_point p2 = c.now();
	printf("Hello world!\n");
	std::chrono::steady_clock::time_point p3 = c.now();
	std::cout << "Hello world!\n";
	std::chrono::steady_clock::time_point p4 = c.now();
	auto printlnTime = (p2 - p);
	auto printfTime = (p3 - p2);
	auto coutTime = (p4 - p3);
	std::println("std::println():\t\t{}\nprintf():\t\t{}\ncout:\t\t\t{}", printlnTime, printfTime, coutTime);
	string file = readTextFile("C:/source/UnisonProg/implementation/unison/test.unison");
	if (file == "INVALID")
		return 1;

	lex::parse::CLexiler lex;
	try {
		lex.ParseString(file);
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