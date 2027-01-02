// error: ambiguous
template <class T, int A = 1> struct mix {}; template <class T> struct lambda { static constexpr int v = 0; };
template <template <class> class F, class T1> struct lambda<F<T1>> { static constexpr int v = 1; }; template <class T1, int A> struct lambda<mix<T1, A>> { static constexpr int v = 4; };
int main() { return lambda<mix<int>>::v; }
