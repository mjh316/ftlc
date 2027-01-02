#include <format>
#include <string>
#include <utility>
namespace my { template <class... T> std::string format(const char*, T&&...) { return "mine"; } int calls = 0; template <class T> void swap(T&, T&) { ++calls; } }
using my::format; using my::swap;
namespace z { std::string g() { return format("{}", 1); } }
int main() { const char* f = "{}"; int a = 1, b = 2; swap(a, b); return format("{}", 1) == "mine" && format(f, 1) == "mine" && z::g() == "mine" && my::calls == 1 && a == 1 ? 0 : 1; }
