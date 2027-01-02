// with: -fpic
#if __PIC__ != 1 || __pic__ != 1
#error pic
#endif
int main() {}
