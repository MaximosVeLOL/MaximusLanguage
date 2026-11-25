#pragma once

#define CREATE_COMMON_TYPE(bits) using u##bits = unsigned __int##bits; using s##bits = signed __int##bits;

CREATE_COMMON_TYPE(8);
CREATE_COMMON_TYPE(16);
CREATE_COMMON_TYPE(32);
CREATE_COMMON_TYPE(64);
using f32 = float;
using f64 = double;
using f128  = long double;