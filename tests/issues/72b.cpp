// with: -fno-exceptions -fno-rtti
#if defined(__cpp_exceptions) || defined(__EXCEPTIONS) || defined(__cpp_rtti) || defined(__GXX_RTTI)
#error macros
#endif
int main() {}
