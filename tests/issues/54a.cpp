#include <type_traits>
template <class T> struct Base { protected: template <class R> using Flag = std::enable_if_t<std::is_integral_v<R>, bool>; };
template <class T> struct Derived : Base<T> { template <class R, typename Base<T>::template Flag<R> = true> Derived(R) {} template <class R, typename Base<T>::template Flag<R> = true> int f(R) { return 0; } };
int main() { Derived<int> d(1); return d.f(2); }
