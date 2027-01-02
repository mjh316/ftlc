#include <array>
#include <tuple>
#include <utility>
template <class Tuple> struct Holder { std::array<int, std::tuple_size<Tuple>::value> s{}; Tuple t; explicit Holder(Tuple&& p) : t(std::move(p)), a{} {} int* a[std::tuple_size<Tuple>::value]; std::array<char, std::tuple_size<Tuple>::value> b; };
template <class T, class U> struct Rep { static_assert(std::tuple_size<T>::value > 0); int z[sizeof(U) + std::tuple_size<T>::value]; };
int main() { Holder<std::tuple<int, double>> h{{1, 2.0}}; Rep<std::tuple<int>, char> r; return h.s.size() - 2 + sizeof(r.z) / 4 - 2; }
