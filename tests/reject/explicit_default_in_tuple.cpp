// error: would use explicit constructor
#include <array>
#include <tuple>
struct E { explicit E() {} };
int main() { std::tuple<E> x{}; std::array<std::tuple<E>, 2> b{}; }
