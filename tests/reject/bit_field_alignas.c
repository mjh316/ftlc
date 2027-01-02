// error: 'alignas' cannot be applied to a bit-field
struct S { alignas(8) unsigned int a : 3; };
int main(void) { return 0; }
