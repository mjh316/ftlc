#include <cstddef>
#include <initializer_list>
#include <vector>
struct Item { const char* Name; int Tag; }; template <typename T> struct Ref { const T* D; std::size_t L; constexpr Ref(const std::initializer_list<T>& I) : D(I.begin()), L(I.size()) {} template <std::size_t N> constexpr Ref(const T (&A)[N]) : D(A), L(N) {} };
constexpr Item data[] = {{"a", 1}, {"b", 2}, {"c", 3}}; constexpr Ref<Item> t{data}; const Ref<Item> u = {data};
int main() { return t.L == 3 && u.L == 3 ? 0 : 1; }
