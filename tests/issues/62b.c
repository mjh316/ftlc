#ifdef __x86_64__
#include <string.h>
#include <sys/mman.h>
typedef int (*F)(int); static int add(int x) { return x + 1; }
struct H { void* p; };
int main(void) { static const unsigned char code[] = {0x8d, 0x47, 0x05, 0xc3}; void* m = mmap(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0); memcpy(m, code, sizeof code);
 F f = (F)m; F g; memcpy(&g, &m, sizeof g); struct H h = {m}; F k = *(F*)&h.p; union { void* v; F f; } u; u.f = add; F s; *(void**)&s = m; return f(1) != 6 || g(1) != 6 || k(1) != 6 || u.f(1) != 2 || s(1) != 6; }
#else
int main(void) { return 0; }
#endif
