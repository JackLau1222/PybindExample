#include "common.h"
#include <string>
#include <cstring>

extern "C" {

int common_add(int a, int b) {
    return a + b;
}

const char* common_greet(const char* name) {
    static std::string s;
    s = std::string("Hello, ") + (name ? name : "world");
    return s.c_str();
}

} // extern "C"
