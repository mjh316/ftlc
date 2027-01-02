#include <cstring>
#define STR2(x) #x
#define STR(x) STR2(x)
#define BOOST_STDLIB_CONFIG <my.hpp>
int main() { return std::strcmp(STR(BOOST_STDLIB_CONFIG), "<my.hpp>"); }
