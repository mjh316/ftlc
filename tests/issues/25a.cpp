template <class Ch> struct base { typedef unsigned umaskex_t; }; 
template <class Ch> struct traits : base<Ch> { typedef unsigned umaskex_t; struct info { const char* n; umaskex_t t; }; static umaskex_t look(const char*); static info const& get(int); };
template <class Ch> typename traits<Ch>::umaskex_t traits<Ch>::look(const char*) { umaskex_t c = 0; return c; }
template <class Ch> typename traits<Ch>::info const& traits<Ch>::get(int j) { static info const s[] = {{"a", umaskex_t(1)}, {0, 0}}; return s[j]; }
int main() { return traits<char>::look("") + traits<char>::get(0).t - 1; }
