#include <array>
template <class E> constexpr auto f() { return std::array<E, sizeof(E)>{}; } template <class E> inline constexpr auto vv = f<E>(); template <class E> inline constexpr std::size_t cv = vv<E>.size();
template <class E> constexpr auto g() -> std::array<E, cv<E>> { return vv<E>; } int main() { return g<int>().size() - 4; }
