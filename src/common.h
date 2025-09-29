#pragma once
#include <string>

#ifdef _WIN32
  #ifdef COMMON_EXPORTS
    #define COMMON_API __declspec(dllexport)
  #else
    #define COMMON_API __declspec(dllimport)
  #endif
#else
  #define COMMON_API
#endif

extern "C" {
COMMON_API int common_add(int a, int b);
COMMON_API const char* common_greet(const char* name);
}
