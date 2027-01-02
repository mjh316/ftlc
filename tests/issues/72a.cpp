template <unsigned A, unsigned B = 0> struct Pair {}; template <unsigned A> using Lone = Pair<A>; template <typename T> struct Cl;
template <unsigned A, unsigned B> struct Cl<Pair<A, B>> { static constexpr int value = 1; }; template <unsigned A> struct Cl<Lone<A>> { static constexpr int value = 2; };
int main() { return Cl<Pair<3>>::value != 2 || Cl<Pair<3, 1>>::value != 1; }
