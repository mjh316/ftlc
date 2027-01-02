namespace N { int Bar(int) { return 1; } struct Bar { static int get() { return 42; } static constexpr int k = 5; }; int test() { return Bar::get() + Bar(1); } int u() { return (Bar::get()) + Bar::k; } }
int Baz(int) { return 1; } struct Baz { static void touch(int& x) { x += 1; } };
int main() { int v = 0; Baz::touch(v); return N::test() - 43 + v - 1 + N::u() - 47; }
