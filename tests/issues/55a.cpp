#include <type_traits>
namespace n { template <class A, class B> using Y = B; }
template <class P, typename n::Y<P, bool>> int f(const P&) { return 0; }
template <class P, typename std::enable_if_t<std::is_integral_v<P>, bool>> int g(const P&) { return 0; }
template <class P, typename std::enable_if_t<std::is_integral_v<P>, bool> = true> int h(const P&) { return 0; }
int main() { return f<int, true>(1) + g<int, true>(1) + h(1); }
