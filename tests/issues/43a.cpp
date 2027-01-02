#include <functional>
#include <vector>
#include <memory>
namespace db { class ADB {}; class Entry { public: virtual ~Entry() {} }; class Catalog { public: explicit Catalog(ADB& d) : o(&d) {} virtual ~Catalog() {} template <class T> T& Cast() { return reinterpret_cast<T&>(*this); } ADB* o; }; template <class T, bool SAFE = true> class vector : public std::vector<T, std::allocator<T>> { public: using original = std::vector<T, std::allocator<T>>; using original::original; }; template <class T> using reference = std::reference_wrapper<T>; }
struct Mgr { db::vector<db::reference<db::Catalog>> get(db::Catalog& c) { db::vector<db::reference<db::Catalog>> r; r.push_back(c); r.push_back(*&c); return r; } };
int main() { db::ADB a; db::Catalog c(a); return Mgr{}.get(c).size() - 2; }
