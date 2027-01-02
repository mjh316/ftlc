// error: final
template <class T> struct O { struct I final { T v; }; }; struct K : O<int>::I {}; int main() { return 0; }
