#if !__has_builtin(__builtin_isinff) || !__has_builtin(__builtin_isinfl) || !__has_builtin(__builtin_isnanf) || !__has_builtin(__builtin_isnanl)
#error has
#endif
#ifdef __builtin_isnanf
#error macro
#endif
int main(void) { volatile double b = 1e100; return !(__builtin_isinff(b) && !__builtin_isinfl(b) && __builtin_isnanf(__builtin_nanf("")) && !__builtin_isnanl(1.0L)); }
