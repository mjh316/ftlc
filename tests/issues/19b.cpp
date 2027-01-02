#include <iterator>
template <bool B> struct en {}; template <> struct en<true> { using type = int; };
namespace r { namespace _ {} using namespace _; namespace im { template <class T> T&& dv(); template <class T> decltype(iter_move(im::dv<T>())) tr(int); template <class T> void tr(long);
template <class T> inline constexpr bool adl = !__is_same(void, decltype(im::tr<T>(42)));
struct fn { template <class I, class = typename en<adl<I&>>::type> constexpr auto operator()(I&& i) const -> decltype(iter_move(i)) { return iter_move(i); }
 template <class I, class = typename en<!adl<I&>>::type, class = void> constexpr auto operator()(I&& i) const -> decltype(*i) { return *i; } }; }
namespace _ { inline constexpr im::fn iter_move{}; } }
namespace u { struct it { int operator*() { return 1; } }; int iter_move(it&) { return 9; } }
int main() { int k = 4; u::it i; return r::iter_move(&k) - 4 + r::iter_move(i) - 9; }
