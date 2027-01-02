#include <utility>
template <unsigned S> struct ds {};
template <class S, class T> struct ie {
 template <class S1, class T1> static int sel(ds<static_cast<unsigned>(sizeof(new T1(std::declval<S1>())))>*);
 template <class S1, class T1> static char sel(...);
 static const bool value = sizeof(sel<S, T>(nullptr)) == sizeof(int); };
struct A { explicit A(int); }; struct B {};
int main() { return !ie<int, A>::value || ie<int, B>::value || !ie<int, long>::value || ie<B, int>::value; }
