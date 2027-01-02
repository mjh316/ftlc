union W { unsigned u[2]; float f[2]; }; union M { unsigned u[2][2]; float f[2][2]; };
__attribute__((noinline)) unsigned p1(union W* p, int n) { unsigned s = 0; for (int i = 1; i <= n; ++i) { *p->f = (float)i; s += *p->u; } return s; }
__attribute__((noinline)) unsigned p2(union M* p, int n) { unsigned s = 0; for (int i = 1; i <= n; ++i) { **p->f = (float)i; s += **p->u; } return s; }
__attribute__((noinline)) unsigned p3(union M* p, int n) { unsigned s = 0; for (int i = 1; i <= n; ++i) { (*p->f)[1] = (float)i; s += (*p->u)[1]; } return s; }
__attribute__((noinline)) unsigned p4(union W* p, int n) { unsigned s = 0; for (int i = 1; i <= n; ++i) { *(p->f + 1) = (float)i; s += *(p->u + 1); } return s; }
int main(void) { union W w = {{0, 0}}; union M m = {{{0, 0}, {0, 0}}}; return p1(&w, 4) != 0x400000 || p2(&m, 4) != 0x400000 || p3(&m, 4) != 0x400000 || p4(&w, 4) != 0x400000; }
