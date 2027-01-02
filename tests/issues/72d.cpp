template <int N> struct int_ {}; struct na {};
template <class F, class T1, int dummy_ = 0> struct bind1 {}; template <class T, int A = 1, int B = A + 1> struct mix {};
template <class T, class Tag, class Arity> struct lambda { static constexpr int v = 0; };
template <template <class P1, class P2> class F, class T1, class T2, class Tag> struct lambda<F<T1, T2>, Tag, int_<2>> { static constexpr int v = 2; };
template <class F, class T1, class Tag> struct lambda<bind1<F, T1>, Tag, int_<2>> { static constexpr int v = 3; };
template <template <class> class F, class T1, class Tag> struct lambda<F<T1>, Tag, int_<1>> { static constexpr int v = 1; };
template <class T1, class Tag> struct lambda<mix<T1>, Tag, int_<1>> { static constexpr int v = 4; };
int main() { return lambda<bind1<int, char>, na, int_<2>>::v != 3 || lambda<mix<int>, na, int_<1>>::v != 4; }
