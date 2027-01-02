#include <execinfo.h>
#include <stdlib.h>
#include <string.h>
int main(void) { void* b[3] = {(void*)0x1234, 0, (void*)~0ul}; char** s = backtrace_symbols(b, 3); if (!s || !strstr(s[0], "[0x1234]") || !s[1][0] || !strstr(s[2], "[0xffffffffffffffff]")) return 1; free(s); s = backtrace_symbols(b, 0); free(s); return 0; }
