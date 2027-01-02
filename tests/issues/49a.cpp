struct H { template <bool B> static int run(int x) { return g += x + B; } static inline int g = 0; static void p() { ++g; } }; struct M { H make() const { return {}; } };
template <class T> void drive(const T& t) { decltype(t.make())::template run<true>(1); decltype(t.make())::p(); }
int main() { drive(M{}); M m; decltype(m.make())::p(); return H::g - 4; }
