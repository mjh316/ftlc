namespace G { struct Pair { int a, b; }; Pair make(int); template <class T> struct Q { T t; }; template <class T> auto mk(T) -> Q<T>; namespace I { struct Z {}; Z f(); } } auto G::make(int v) -> Pair { return Pair{v, v}; } template <class T> auto G::mk(T t) -> Q<T> { return {t}; } auto G::I::f() -> Z { return {}; }
int main() { G::I::f(); return G::make(3).a == 3 && G::mk(4).t == 4 ? 0 : 1; }
