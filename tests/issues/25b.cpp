namespace x { template <class C> struct tr; typedef tr<char> early;
namespace detail { typedef unsigned ux; template <class C> struct base { bool is(C c, ux m) const { return 0; } }; }
template <class C> struct tr : detail::base<C> { static int hash(C c) { return 1; } };
template <> inline int tr<char>::hash(char c) { return 3; } }
int main() { x::tr<char> t; return x::tr<char>::hash(0) - 3 + t.is(0, 1); }
