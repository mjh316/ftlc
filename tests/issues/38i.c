#include <malloc.h>
int main(void) { struct mallinfo2 m = mallinfo2(); struct mallinfo n = mallinfo(); return (long)m.uordblks < 0 || n.uordblks < 0; }
