#include <array>
#include <string>
#include <vector>
template <int N> struct B { char array[2 * N]; static_assert(sizeof(array) == 80); }; template <int N> struct C { char vector[2 * N]; static_assert(sizeof(vector) == 80); }; template <int N> struct D { char string[2 * N]; static_assert(sizeof(string) == 80); static_assert(sizeof string == 80); };
int main() { B<40> b; C<40> c; D<40> d; return sizeof(b) + sizeof(c) + sizeof(d) - 240; }
