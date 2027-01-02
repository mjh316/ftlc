template <int... N> struct tag {};
template <int... Ns> int run() { return [](const tag<Ns>&..., auto&& x, const auto&...) { return x; }(tag<Ns>{}..., 0, 1, 2); }
int main() { return run<1, 2>() + []<int... Ns>(tag<Ns...>) { return [](const tag<Ns>&..., auto&& x, const auto&...) { return x; }(tag<Ns>{}..., 0, 5); }(tag<1, 2>{}); }
