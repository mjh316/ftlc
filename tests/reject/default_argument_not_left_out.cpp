// error: ambiguous
template <class A, int B = 0> struct Pair {}; template <class T> constexpr int q = 0; template <template <class> class TT, class A> constexpr int q<TT<A>> = 1; template <class A, int B> constexpr int q<Pair<A, B>> = 2;
int main() { return q<Pair<int, 0>>; }
