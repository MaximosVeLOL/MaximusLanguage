#include <ml/lexiler.hpp>
#include <fstream>
#include <print>


int main(int argc, char* argv[]) {
	const char* name = nullptr;
	if (argc == 1) {
		name = "C:\\source\\MaximusLanguage\\maxlang\\first.maxlang";
	}
	else name = argv[2];
	std::ifstream input(name);
	if (!input) {
		std::println("Failed to open {}.", name);
		return -1;
	}
	input.seekg(0, input.end);
	size_t fSize = input.tellg();
	input.seekg(0, input.beg);
	char* file = new char[fSize - 1];
	input.read(file, fSize);
	file[fSize - 2] = '\0';
	ml::compiler::lex::CLexiler lex;
	lex.BeginParse(file, strlen(file));
	lex.Print();
}