template <class T> struct O { struct I { static_assert(sizeof(T) != 1, "no"); T v; }; class J; enum E { a }; I* p = nullptr; int f() { I i{}; return i.v; } struct K { typename T::nope x; }; }; template <class T> class O<T>::J { static_assert(sizeof(T) == 99); }; O<char> o; O<int> q;
int main() { return q.f() + O<int>::I{}.v; }
