#include <netinet/in.h>
int main(void) { struct in6_addr a = in6addr_loopback, b = IN6ADDR_LOOPBACK_INIT, c = in6addr_any; return IN6_IS_ADDR_LOOPBACK(&in6addr_loopback) && a.s6_addr[15] == 1 && b.s6_addr[15] == 1 && c.s6_addr[15] == 0 ? 0 : 1; }
