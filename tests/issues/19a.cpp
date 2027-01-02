template <class T> concept tr = requires { typename T::type; };
template <class T, class U> concept same = __is_same(T, U);
template <tr T> using _t = typename T::type;
template <bool B, class T = void> struct en {}; template <class T> struct en<true, T> { using type = T; };
template <class T, T V> struct ic { static constexpr T value = V; using value_type = T; using type = ic; };
template <class T> concept integral = requires { typename T::type; typename T::value_type; typename T::type::value_type; } && same<typename T::value_type, typename T::type::value_type> && requires { T::value; requires same<decltype(T::value), const typename T::value_type>; };
template <integral T> constexpr typename T::type::value_type _v = T::type::value;
template <bool B> using bool_ = ic<bool, B>;
template <class...> struct if1 {};
template <class If> requires integral<If> struct if1<If> : en<_v<If>> {};
template <class If, class T> requires integral<If> struct if1<If, T> : en<_v<If>, T> {};
template <class... A> using if_ = _t<if1<A...>>;
template <bool If, class... A> using if_c = _t<if1<bool_<If>, A...>>;
template <class T> if_c<!false> f(T& a) {}
template <class T> if_<bool_<true>> g(T& a) {}
template <class T> if_c<!false, void> h(T& a) {}
int main() { int a; f(a); }
