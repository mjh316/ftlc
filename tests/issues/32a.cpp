#include <algorithm>
#include <deque>
#include <iterator>
#include <map>
#include <string>
#include <type_traits>
#include <vector>
template <class C> constexpr bool ok = std::is_same_v<decltype(std::declval<C&>().rend()), std::reverse_iterator<typename C::iterator>> && std::is_same_v<decltype(std::declval<const C&>().rbegin()), std::reverse_iterator<typename C::const_iterator>> && std::is_same_v<typename C::reverse_iterator, std::reverse_iterator<typename C::iterator>>;
static_assert(ok<std::vector<int>> && ok<std::string> && ok<std::deque<int>> && ok<std::map<int, int>>);
int main() { std::vector<int> v{1, 2, 3}; auto it = std::find_if(std::make_reverse_iterator(v.end()), v.rend(), [](int x) { return x == 2; }); return it != v.rend() && *it == 2 && it.base() == v.begin() + 2 ? 0 : 1; }
