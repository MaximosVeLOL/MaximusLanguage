#include <ml/lexiler.hpp>


const char* basicFile =
"int main() {\n"
"\treturn 0;\n"
"}";



int main() {
	ml::compiler::lex::CLexiler lex;
	lex.BeginParse(basicFile);
}