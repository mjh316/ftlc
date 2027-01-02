template <class A, int B = 0> struct Pair {}; template <class T, class U = int> struct D {};
template <class T> constexpr int q = 0; template <template <class> class TT, class A> constexpr int q<TT<A>> = 1; template <class A> constexpr int q<Pair<A, 1>> = 3;
template <class T> struct X { static constexpr int v = 0; }; template <template <class> class TT, class A> struct X<TT<A>> { static constexpr int v = 1; }; template <class A> struct X<D<A, long>> { static constexpr int v = 2; };
template <class A, class B> struct Y { static constexpr int v = X<D<A, B>>::v; }; template <class A> struct Z { static constexpr int v = X<D<A, long>>::v * 10 + X<D<A, char>>::v; };
int main() { return q<Pair<int, 1>> != 3 || q<Pair<int, 0>> != 1 || Y<int, int>::v != 1 || Z<int>::v != 20; }
