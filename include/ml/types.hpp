#pragma once

#include <ml/libapi.hpp>
#include <vector>
#include <string>

using std::string;
using std::vector;


ML_BEGIN

#define _ML_DEFINE_BASICTYPE(bits) using u##bits = unsigned __int##bits; using s##bits = signed __int##bits;

_ML_DEFINE_BASICTYPE(8);
_ML_DEFINE_BASICTYPE(16);
_ML_DEFINE_BASICTYPE(32);
_ML_DEFINE_BASICTYPE(64);

ML_END