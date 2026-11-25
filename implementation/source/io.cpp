#include <libapi.hpp>
#include <print>

UNISON_API void __println(const char* p_Message) {
	std::println("{}", p_Message);
}