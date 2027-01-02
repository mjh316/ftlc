// error: cannot be applied to a bit-field
struct S { alignas(16) _BitInt(100) a : 80; }; int main(void) { return 0; }
