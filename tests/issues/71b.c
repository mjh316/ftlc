// with: -fno-strict-aliasing
#include <stdint.h>
#include <string.h>
#define NI __attribute__((noinline))
#ifdef __x86_64__
#pragma GCC push_options
#pragma GCC target("avx2")
#endif
NI static void f0(int32_t * d, const int32_t * s, const uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r0(volatile int32_t * d, const volatile int32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f1(int32_t *restrict d, const int32_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r1(volatile int32_t * d, const volatile int32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f2(int32_t *restrict d, const int32_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r2(volatile int32_t * d, const volatile int32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f3(int32_t * d, const int32_t * s, const uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void r3(volatile int32_t * d, const volatile int32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void f4(int32_t *restrict d, const int32_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r4(volatile int32_t * d, const volatile int32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f5(uint32_t *restrict d, const uint32_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r5(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f6(uint32_t * d, const uint32_t * s, const uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r6(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f7(uint32_t *restrict d, const uint32_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r7(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f8(uint32_t *restrict d, const uint32_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void r8(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void f9(uint32_t * d, const uint32_t * s, const uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r9(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f10(int64_t *restrict d, const int64_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r10(volatile int64_t * d, const volatile int64_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f11(int64_t *restrict d, const int64_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r11(volatile int64_t * d, const volatile int64_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f12(int64_t * d, const int64_t * s, const uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r12(volatile int64_t * d, const volatile int64_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f13(int64_t *restrict d, const int64_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void r13(volatile int64_t * d, const volatile int64_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void f14(int64_t *restrict d, const int64_t *restrict s, const uint8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r14(volatile int64_t * d, const volatile int64_t * s, const volatile uint8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f15(int32_t * d, const int32_t * s, const int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r15(volatile int32_t * d, const volatile int32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f16(int32_t *restrict d, const int32_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r16(volatile int32_t * d, const volatile int32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f17(int32_t *restrict d, const int32_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r17(volatile int32_t * d, const volatile int32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f18(int32_t * d, const int32_t * s, const int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void r18(volatile int32_t * d, const volatile int32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void f19(int32_t *restrict d, const int32_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r19(volatile int32_t * d, const volatile int32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f20(uint32_t *restrict d, const uint32_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r20(volatile uint32_t * d, const volatile uint32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f21(uint32_t * d, const uint32_t * s, const int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r21(volatile uint32_t * d, const volatile uint32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f22(uint32_t *restrict d, const uint32_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r22(volatile uint32_t * d, const volatile uint32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f23(uint32_t *restrict d, const uint32_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void r23(volatile uint32_t * d, const volatile uint32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void f24(uint32_t * d, const uint32_t * s, const int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r24(volatile uint32_t * d, const volatile uint32_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f25(int64_t *restrict d, const int64_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r25(volatile int64_t * d, const volatile int64_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f26(int64_t *restrict d, const int64_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r26(volatile int64_t * d, const volatile int64_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f27(int64_t * d, const int64_t * s, const int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r27(volatile int64_t * d, const volatile int64_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f28(int64_t *restrict d, const int64_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void r28(volatile int64_t * d, const volatile int64_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void f29(int64_t *restrict d, const int64_t *restrict s, const int8_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r29(volatile int64_t * d, const volatile int64_t * s, const volatile int8_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f30(int32_t * d, const int32_t * s, const uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r30(volatile int32_t * d, const volatile int32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f31(int32_t *restrict d, const int32_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r31(volatile int32_t * d, const volatile int32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f32(int32_t *restrict d, const int32_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r32(volatile int32_t * d, const volatile int32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f33(int32_t * d, const int32_t * s, const uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void r33(volatile int32_t * d, const volatile int32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void f34(int32_t *restrict d, const int32_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r34(volatile int32_t * d, const volatile int32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f35(uint32_t *restrict d, const uint32_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r35(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f36(uint32_t * d, const uint32_t * s, const uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r36(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f37(uint32_t *restrict d, const uint32_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r37(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f38(uint32_t *restrict d, const uint32_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void r38(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void f39(uint32_t * d, const uint32_t * s, const uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r39(volatile uint32_t * d, const volatile uint32_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f40(int64_t *restrict d, const int64_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r40(volatile int64_t * d, const volatile int64_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f41(int64_t *restrict d, const int64_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r41(volatile int64_t * d, const volatile int64_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f42(int64_t * d, const int64_t * s, const uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r42(volatile int64_t * d, const volatile int64_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f43(int64_t *restrict d, const int64_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void r43(volatile int64_t * d, const volatile int64_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void f44(int64_t *restrict d, const int64_t *restrict s, const uint16_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r44(volatile int64_t * d, const volatile int64_t * s, const volatile uint16_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f45(int32_t * d, const int32_t * s, const int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r45(volatile int32_t * d, const volatile int32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f46(int32_t *restrict d, const int32_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r46(volatile int32_t * d, const volatile int32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f47(int32_t *restrict d, const int32_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r47(volatile int32_t * d, const volatile int32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f48(int32_t * d, const int32_t * s, const int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void r48(volatile int32_t * d, const volatile int32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int32_t)i; else d[i] = s[i] - 3; } }
NI static void f49(int32_t *restrict d, const int32_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r49(volatile int32_t * d, const volatile int32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f50(uint32_t *restrict d, const uint32_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r50(volatile uint32_t * d, const volatile uint32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f51(uint32_t * d, const uint32_t * s, const int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r51(volatile uint32_t * d, const volatile uint32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f52(uint32_t *restrict d, const uint32_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r52(volatile uint32_t * d, const volatile uint32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f53(uint32_t *restrict d, const uint32_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void r53(volatile uint32_t * d, const volatile uint32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (uint32_t)i; else d[i] = s[i] - 3; } }
NI static void f54(uint32_t * d, const uint32_t * s, const int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r54(volatile uint32_t * d, const volatile uint32_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void f55(int64_t *restrict d, const int64_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void r55(volatile int64_t * d, const volatile int64_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] > 100 ? s[i] : 0; } }
NI static void f56(int64_t *restrict d, const int64_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void r56(volatile int64_t * d, const volatile int64_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] < 3) d[i] = s[i]; } }
NI static void f57(int64_t * d, const int64_t * s, const int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void r57(volatile int64_t * d, const volatile int64_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { d[i] = a[i] != 0 ? s[i] : d[i] + 1; } }
NI static void f58(int64_t *restrict d, const int64_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void r58(volatile int64_t * d, const volatile int64_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] == 5) d[i] = s[i] + (int64_t)i; else d[i] = s[i] - 3; } }
NI static void f59(int64_t *restrict d, const int64_t *restrict s, const int32_t *restrict a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
NI static void r59(volatile int64_t * d, const volatile int64_t * s, const volatile int32_t * a, int n) { for (int i = 0; i < n; i++) { if (a[i] >= 200 && s[i] != 7) d[i] = s[i]; } }
#ifdef __x86_64__
#pragma GCC pop_options
#endif
static _Alignas(64) unsigned char A[4096], S[4096], D[4096], E[4096]; static uint32_t seed = 7; static int bad;
static void fill(void) { for (int i = 0; i < 4096; i++) seed = seed * 1103515245u + 12345u, A[i] = (unsigned char)(seed >> 24), S[i] = (unsigned char)((seed >> 16) & 15), E[i] = D[i] = (unsigned char)(i & 7); }
#define RUN(K, X, Y) for (int n = 0; n < 200; n += 1 + n / 4) { fill(); f##K((X *)(D + 64), (X *)(S + 32), (Y *)(A + 4), n); r##K((X *)(E + 64), (X *)(S + 32), (Y *)(A + 4), n); bad += memcmp(D, E, sizeof D) != 0; }
int main(void) {
#ifdef __x86_64__
    if (!__builtin_cpu_supports("avx2")) return 0;
#endif
    RUN(0, int32_t, uint8_t);
    RUN(1, int32_t, uint8_t);
    RUN(2, int32_t, uint8_t);
    RUN(3, int32_t, uint8_t);
    RUN(4, int32_t, uint8_t);
    RUN(5, uint32_t, uint8_t);
    RUN(6, uint32_t, uint8_t);
    RUN(7, uint32_t, uint8_t);
    RUN(8, uint32_t, uint8_t);
    RUN(9, uint32_t, uint8_t);
    RUN(10, int64_t, uint8_t);
    RUN(11, int64_t, uint8_t);
    RUN(12, int64_t, uint8_t);
    RUN(13, int64_t, uint8_t);
    RUN(14, int64_t, uint8_t);
    RUN(15, int32_t, int8_t);
    RUN(16, int32_t, int8_t);
    RUN(17, int32_t, int8_t);
    RUN(18, int32_t, int8_t);
    RUN(19, int32_t, int8_t);
    RUN(20, uint32_t, int8_t);
    RUN(21, uint32_t, int8_t);
    RUN(22, uint32_t, int8_t);
    RUN(23, uint32_t, int8_t);
    RUN(24, uint32_t, int8_t);
    RUN(25, int64_t, int8_t);
    RUN(26, int64_t, int8_t);
    RUN(27, int64_t, int8_t);
    RUN(28, int64_t, int8_t);
    RUN(29, int64_t, int8_t);
    RUN(30, int32_t, uint16_t);
    RUN(31, int32_t, uint16_t);
    RUN(32, int32_t, uint16_t);
    RUN(33, int32_t, uint16_t);
    RUN(34, int32_t, uint16_t);
    RUN(35, uint32_t, uint16_t);
    RUN(36, uint32_t, uint16_t);
    RUN(37, uint32_t, uint16_t);
    RUN(38, uint32_t, uint16_t);
    RUN(39, uint32_t, uint16_t);
    RUN(40, int64_t, uint16_t);
    RUN(41, int64_t, uint16_t);
    RUN(42, int64_t, uint16_t);
    RUN(43, int64_t, uint16_t);
    RUN(44, int64_t, uint16_t);
    RUN(45, int32_t, int32_t);
    RUN(46, int32_t, int32_t);
    RUN(47, int32_t, int32_t);
    RUN(48, int32_t, int32_t);
    RUN(49, int32_t, int32_t);
    RUN(50, uint32_t, int32_t);
    RUN(51, uint32_t, int32_t);
    RUN(52, uint32_t, int32_t);
    RUN(53, uint32_t, int32_t);
    RUN(54, uint32_t, int32_t);
    RUN(55, int64_t, int32_t);
    RUN(56, int64_t, int32_t);
    RUN(57, int64_t, int32_t);
    RUN(58, int64_t, int32_t);
    RUN(59, int64_t, int32_t);
    return bad != 0;
}
