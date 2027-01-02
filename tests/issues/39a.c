#if __has_builtin(__builtin_isnanf)
int a(void) { return __builtin_isnanf(1.0f); }
#else
int a(void) { return 0; }
#endif
#if __has_builtin(__builtin_isnormalf)
int b(void) { return __builtin_isnormalf(0.0f); }
#else
int b(void) { return 0; }
#endif
#if __has_builtin(__builtin_isinff)
int c(void) { return __builtin_isinff(0.0f); }
#else
int c(void) { return 0; }
#endif
int main(void) { return a() || b() || c(); }
