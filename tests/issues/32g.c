#include <execinfo.h>
int main(void) { void* b[4]; return backtrace(b, 4) >= 0 ? 0 : 1; }
