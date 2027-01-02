// with: aux/60a_c.c
#include <functional>
enum class E { a, b };
struct R { std::function<int(E)> cb; };
int main() { R r; r.cb = [](E e) { return e == E::b ? 0 : 1; }; return r.cb(E::b); }
