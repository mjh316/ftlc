#include <array>
#include <type_traits>
template <class E> constexpr auto f() { return std::array<E, sizeof(E)>{}; } template <class E> inline constexpr auto vv = f<E>(); template <class E> inline constexpr std::size_t cv = vv<E>.size();
template <class E> constexpr auto g() -> std::array<E, cv<E>> { return vv<E>; } template <class E> constexpr auto h() -> std::enable_if_t<cv<E> == 4, int> { return 1; } template <class E> constexpr auto h() -> std::enable_if_t<cv<E> != 4, int> { return 2; }
template <class T> inline constexpr bool small = sizeof(T) < 4; template <class T, std::enable_if_t<small<T>, int> = 0> int k(T) { return 1; } template <class T, std::enable_if_t<!small<T>, int> = 0> int k(T) { return 2; }
template <class T> inline constexpr int rank = 0; template <class T> inline constexpr int rank<T*> = 1 + rank<T>; template <int N> struct tag { static constexpr int v = N; }; template <class T> tag<rank<T>> r(T) { return {}; } template <class T, class U = tag<rank<T>>> struct S { static constexpr int v = U::v; }; template <class T> struct P { static constexpr int v = 0; }; template <class T> requires(small<T>) struct P<T> { static constexpr int v = 1; };
int main() { int** p = nullptr; return !(g<int>().size() == 4 && h<int>() == 1 && h<long>() == 2 && k('a') == 1 && k(1) == 2 && decltype(r(p))::v == 2 && S<int*>::v == 1 && P<char>::v == 1 && P<long>::v == 0); }
