#pragma once

class CAssert {
	static void Condition(bool p_Condition, const char* p_Message) consteval {
		if (p_Condition)
			return;
		throw p_Message;
		//static_assert(p_Condition, p_Message);
	}
};