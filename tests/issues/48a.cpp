struct P { int v; friend bool same(const P& a, const P& b) { return a.v == b.v; } template <class = void> friend bool same(const P& a, const char*) { return a.v == 0; } friend bool eq(const P& a, const P& b) { return same(a, b); } friend bool z(const P& a) { return same(a, "x"); } };
int main() { return eq(P{1}, P{1}) && z(P{0}) && same(P{2}, P{2}) ? 0 : 1; }
