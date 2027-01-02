#include <stdint.h>
__attribute__((noinline)) void k(uint32_t* restrict d, const uint32_t* restrict s, const uint8_t* restrict a, int n) { for (int i = 0; i < n; i++) d[i] = a[i] > 127 ? s[i] : 0u; }
int main(void) { uint32_t s[100], d[101] = {0}; uint8_t a[100]; for (int i = 0; i < 100; i++) s[i] = i * 7 + 1, a[i] = i * 37; d[99] = 9; k(d, s, a, 99); for (int i = 0; i < 99; i++) if (d[i] != (a[i] > 127 ? s[i] : 0)) return 1; return d[99] != 9; }
