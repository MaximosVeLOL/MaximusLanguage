#pragma once

#ifdef UnisonStandardLib_EXPORTS
#define UNISON_API __declspec(dllexport)
#else
#define UNISON_API __declspec(dllimport)
#endif