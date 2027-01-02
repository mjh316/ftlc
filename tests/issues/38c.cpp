#include <functional>
#include <vector>
namespace d { template <class T> struct vector : std::vector<T> { using std::vector<T>::vector; using original = std::vector<T>; }; template <class T> struct optional_ptr { T* p; optional_ptr(T& t) : p(&t) {} }; }
int main() { int x = 3; std::vector<std::reference_wrapper<int>> v; v.push_back(x); d::vector<std::reference_wrapper<int>> w; w.push_back(x); d::vector<d::optional_ptr<int>> o; o.push_back(x); w[0].get() = 4; return x == 4 && v[0] == 4 ? 0 : 1; }
