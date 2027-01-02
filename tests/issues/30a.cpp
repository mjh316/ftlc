// with: -fPIC
#if __PIC__ != 2 || __pic__ != 2
#error pic
#endif
int main() {}
