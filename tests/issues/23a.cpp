#include <type_traits>
template <class B> struct number { B v; number() = default; template <class U> number(const U& u, typename std::enable_if<std::is_arithmetic<U>::value && std::is_convertible<U, B>::value>::type* = nullptr) : v(u) {} template <class U> explicit number(const U& u, typename std::enable_if<!std::is_convertible<U, B>::value>::type* = nullptr) : v() {} };
int main() { number<long long> n = 1; const number<long> m = 2; return n.v + m.v - 3; }
