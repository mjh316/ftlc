// A tuple type already used with {} must still work as a braced array's element.
#include <array>
#include <string>
#include <tuple>
using P = std::tuple<long, long>;
using N = std::tuple<P, std::tuple<int, std::string>>;
template <class T> std::array<T, 3> filled(const T& v) {
    std::array<T, 3> b{};
    if (b[2] != T{}) return b;
    b.fill(v);
    return b;
}
int main() {
    P x{};
    N y{};
    std::array<P, 4> a{};
    P c[2]{};
    std::array<N, 2> n{{y}};   // the second element is value-initialized
    if (a[3] != x || c[1] != x || n[1] != y) return 1;
    return filled(N{P{1, 2}, {3, "four"}})[2] == N{P{1, 2}, {3, "four"}} ? 0 : 2;
}
