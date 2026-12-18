#pragma once


#define ML_BEGIN namespace ml {

#define ML_END }

#ifdef MaximusLanguage_EXPORTS
#define ML_API __declspec(dllexport)
#else
#define ML_API __declspec(dllimport)
#endif