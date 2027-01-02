#ifdef __x86_64__
#include <string.h>
#include <sys/mman.h>
typedef struct { int r; int* out; } A; typedef int (*F)(A*);
int main(void) { static const unsigned char code[] = {0xc7, 0x07, 0x2a, 0, 0, 0, 0xc3}; void* m = mmap(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); memcpy(m, code, sizeof code); A a = {0}; union { void* v; F f; } u; u.v = m; u.f(&a); return a.r != 42; }
#else
int main(void) { return 0; }
#endif
