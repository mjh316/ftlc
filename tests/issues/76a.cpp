// std: c++17
#include <array>
#include <cstddef>
#include <string_view>
#include <type_traits>
#include <utility>
namespace me {
template <auto V> constexpr auto n() noexcept { constexpr std::string_view s{__PRETTY_FUNCTION__, sizeof(__PRETTY_FUNCTION__) - 1}; return s; }
constexpr std::string_view pretty(std::string_view name) noexcept { for (std::size_t i = name.size(); i > 0; --i) { char c = name[i - 1]; if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_')) { name.remove_prefix(i); break; } } if (name.size() > 0 && ((name[0] >= 'a' && name[0] <= 'z') || (name[0] >= 'A' && name[0] <= 'Z') || name[0] == '_')) return name; return {}; }
template <typename E, E V> constexpr auto nv() noexcept { constexpr auto s = n<V>(); return pretty(s.substr(0, s.find_first_of(";]", s.find("V = ")))); }
template <typename E, auto V> constexpr bool is_valid() noexcept { return nv<E, static_cast<E>(V)>().size() != 0; }
template <typename E, int O> constexpr E value(std::size_t i) noexcept { return static_cast<E>(static_cast<int>(i) + O); }
template <std::size_t N> constexpr std::size_t values_count(const bool (&v)[N]) noexcept { std::size_t c = 0; for (std::size_t i = 0; i < N; ++i) if (v[i]) ++c; return c; }
template <typename E, int Min, std::size_t... I> constexpr auto values(std::index_sequence<I...>) noexcept { constexpr bool valid[sizeof...(I)] = {is_valid<E, value<E, Min>(I)>()...}; constexpr std::size_t count = values_count(valid); if constexpr (count > 0) { std::array<E, count> v{}; for (std::size_t i = 0, k = 0; k < count; ++i) if (valid[i]) v[k++] = value<E, Min>(i); return v; } else return std::array<E, 0>{}; }
template <typename E> inline constexpr auto values_v = values<E, -8>(std::make_index_sequence<40>{});
template <typename E> inline constexpr std::size_t count_v = values_v<E>.size();
template <typename E, typename D = std::decay_t<E>, std::enable_if_t<std::is_enum_v<D>, int> = 0> [[nodiscard]] constexpr auto enum_values() noexcept -> std::array<D, count_v<D>> { return values_v<D>; }
template <typename E> [[nodiscard]] constexpr auto enum_count() noexcept -> std::enable_if_t<std::is_enum_v<E>, std::size_t> { return count_v<E>; }
template <typename E, std::size_t... I> constexpr auto names(std::index_sequence<I...>) noexcept { return std::array<std::string_view, sizeof...(I)>{{nv<E, values_v<E>[I]>()...}}; }
template <typename E> inline constexpr auto names_v = names<E>(std::make_index_sequence<count_v<E>>{});
template <typename E> constexpr std::string_view enum_name(E e) noexcept { for (std::size_t i = 0; i < count_v<E>; ++i) if (values_v<E>[i] == e) return names_v<E>[i]; return {}; } }
enum class Color { Red = -3, Green, Blue = 7 }; enum Old : unsigned char { a1 = 1, b2 = 20 }; namespace q { enum class In { x_y, Z }; }
static_assert(me::enum_count<Color>() == 3); constexpr auto k = me::enum_values<Color>(); static_assert(k.size() == 3 && k[2] == Color::Blue); static_assert(me::enum_name(Color::Green) == "Green"); static_assert(me::enum_name(q::In::x_y) == "x_y" && me::enum_count<Old>() == 2);
int main() { Color c = Color::Blue; return me::enum_name(c) == "Blue" && me::enum_name(b2) == "b2" && me::enum_values<const Color&>()[0] == Color::Red ? 0 : 1; }
