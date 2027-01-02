#ifdef __x86_64__
#include <mmintrin.h>
#ifndef __MMX__
#error mmx
#endif
static long bits(__m64 x) { return _mm_cvtm64_si64(x); }
int main(void) { __m64 n = _mm_set_pi16(-4, 5, -6, 7), k = _mm_cvtsi64_m64(2), big = _mm_cvtsi64_m64(64); if (bits(_mm_srl_si64(n, k)) != (long)((unsigned long)bits(n) >> 2) || bits(_mm_sra_pi16(n, k)) != bits(_mm_set_pi16(-1, 1, -2, 1)) || bits(_mm_sra_pi32(n, k)) != bits(_mm_set_pi32((int)(-4u << 16 | 5) >> 2, (int)(-6u << 16 | 7) >> 2)) || bits(_mm_sll_si64(n, big)) || bits(_mm_srl_pi16(n, big)) || bits(_mm_sra_pi16(n, big)) != bits(_mm_set_pi16(-1, 0, -1, 0))) return 2;
 __m64 x = _mm_set_pi16(1, 2, 3, 4), c = _mm_cvtsi32_si64(1); __m64 r = _mm_sll_pi16(x, c); r = _mm_sll_pi32(r, c); r = _mm_sll_si64(r, c); r = _mm_srl_pi16(r, c); r = _mm_srl_pi32(r, c); int v = _mm_cvtsi64_si32(r); _mm_empty(); return v != ((((3u << 16 | 4) << 3 & 0xfffefffe) >> 1 & 0x7fff7fff) >> 1); }
#else
int main(void) { return 0; }
#endif
