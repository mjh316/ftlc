template <class C> struct tr; namespace d { template <class C> struct dflt { typedef tr<C> type; }; } template <class C, class I = typename d::dflt<C>::type> struct rt;
namespace d { template <class C, unsigned long N = sizeof(C)> struct base { protected: static bool is(int, C, unsigned m) { return m; } void imbue(int) {} };
template <class C> struct base<C, 1> { protected: bool is(int const&, C, unsigned m) const { return m; } void imbue(int) {} }; }
template <class C> struct tr : d::base<C> { typedef d::base<C> base_type; int z = 0; int* q = &z; tr() : base_type() { this->imbue(1); } bool isctype(C c, unsigned m) const { return this->base_type::is(*this->q, c, m); } int imbue(int l) { this->base_type::imbue(l); return l; } static int hash(C); };
template <> inline int tr<char>::hash(char c) { return 2; }
template <class C, class I> struct rt : I { rt() : I() {} };
template <class T> struct fin { bool b; fin(T const& t) { b = t.isctype(static_cast<char>(1), 1); } };
int main() { rt<char> t; fin<rt<char>> f(t); return !f.b; }
