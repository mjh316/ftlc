#include <source_location>
#include <string_view>
struct S { enum class E { VALUE = 3, OTHER = 4 }; };
template <auto... Vs> constexpr std::string_view pk() { return std::source_location::current().function_name(); }
template <auto V> constexpr std::string_view one() { return std::source_location::current().function_name(); }
int main() { return pk<S::E::VALUE, S::E::OTHER>().find("VALUE") == std::string_view::npos || pk<S::E::VALUE, S::E::OTHER>().find("OTHER") == std::string_view::npos || one<S::E::VALUE>().find("VALUE") == std::string_view::npos || pk<1, 2>().find("2") == std::string_view::npos; }
