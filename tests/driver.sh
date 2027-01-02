#!/usr/bin/env bash
# Usage: tests/driver.sh <ftlc>: checks of options and warnings, by issue number.
set -u
cc=$(realpath "$1") || exit 2
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
cd "$tmp" || exit 2
exec < /dev/null
export FTLC_NOCACHE=1
pass=0 fail=0
check() { if [ "$2" = "$3" ]; then pass=$((pass + 1)); else echo "FAIL $1: expected '$3', got '$2'"; fail=$((fail + 1)); fi; }
printf 'int main() { unsigned u = 5; int n{u}; return n - 5; }\n' > narrow.cpp
"$cc" narrow.cpp -o narrow 2> log; check 45-default $? 0
"$cc" -fstrict-std narrow.cpp -o narrow 2> log; check 45-strict $? 1
for h in bit charconv expected filesystem format ranges span ftl/sha256.h; do echo "#include <$h>"; done > inc.cpp
echo 'int main() { return 0; }' >> inc.cpp
"$cc" -std=c++23 -Winclude --color=never -fsyntax-only inc.cpp 2> log; check 66-exit $? 0; check 66 "$(grep -c 'unused include <' log)" 8
{
    printf '#include <cstddef>\n#include <string_view>\nstd::size_t caller(std::string_view s);\nint main() { return caller("ab") == 0; }\n'
    for i in $(seq 450); do echo "int pad$i(int x) { return x + $i; }"; done
    printf 'std::size_t helper(std::string_view s) {\n    std::size_t a = 0;\n    for (char c : s) {\n        switch (c) {\n'
    k=5; for c in a b c d e f g h i j k l m n o p q; do echo "        case '$c': a = (a * $k) ^ (a >> $((k % 7 + 1))); if (a % $k == 1) a += $k; break;"; k=$((k + 6)); done
    printf '        default: a += c; break;\n        }\n    }\n    return a;\n}\n'
    printf 'std::size_t caller(std::string_view s) {\n    std::size_t t = 0;\n    for (std::size_t i = 0; i < s.size(); ++i) {\n        t += helper(s.substr(i)); // call\n        t ^= helper(s.substr(0, i));\n    }\n    return t;\n}\n'
} > perf.cpp
"$cc" -O2 -Wperf --color=never perf.cpp -o perf 2> log
check 67 "$(sed -n 's/^perf.cpp:\([0-9]*\):.* not inlined.*/\1/p' log | head -1)" "$(grep -n '// call' perf.cpp | cut -d: -f1)"
printf '#include <iostream>\n\nint main(int argc, char** argv) {\n    std::cout << (argc > 1 ? argv[0] : "v=") << 7 << std::endl;\n    return 0;\n}\n' > facts.cpp
"$cc" -O3 --facts=facts.json facts.cpp -o facts 2> log; check 68-exit $? 0
check 68 "$(grep -o '"at": *"[^"]*"' facts.json | sed 's/.*:\([0-9]*\)"/\1/' | awk '$1 > 6' | wc -l)" 0
printf 'int tp(int x) {\n    return x * 3;\n    return -1;\n}\n' > tp.c
printf 'int tp(int x);\nint main(void) { return tp(7) - 21; }\n' > use.c
"$cc" -c -w tp.c -o tp.o 2> log
"$cc" -Wall -Werror use.c tp.o -o use 2> log && ./use; check 73-object $? 0
"$cc" -Wall -Werror use.c tp.c -o use 2> log; check 73-source $? 1
printf 'constexpr int limit = 0;\nstruct M {\n    bool a = false;\n    int n = limit;\n    bool b = false;\n};\nint main() { return sizeof(M) - 12; }\n' > pad.cpp
"$cc" -Wpadding --color=never -fsyntax-only pad.cpp 2> log; check 74-exit $? 0
check 74-warns "$(grep -c 'Wpadding' log)" 1; check 74 "$(grep -c 'no fix-it' log)" 0
printf '#include <stdio.h>\nint tp(int x);\nint main(int n, char** v) { printf("%%d %%d %%s", tp(1), n, n > 1 ? v[1] : ""); return 0; }\n' > args.c
"$cc" --diff-opt args.c tp.o > out 2> log; check 75-diff-opt $? 0
check 75-objects-first "$("$cc" run tp.o args.c -- foo 2> log)" "3 2 foo"
check 75-run "$("$cc" run args.c tp.o -- foo 2> log)" "3 2 foo"
printf 'int main() { signed char c{200}; return c; }\n' > nar2.cpp
"$cc" -fstrict-std nar2.cpp -o nar2 2> log; check 45-strict-constant $? 1
"$cc" -fmodule-only -fsyntax-only use.c 2> log; check 32-fmodule-only $? 0
printf '#ifdef __PIC__\n#error pic\n#endif\nint main() {}\n' > pic.cpp
"$cc" -U__PIC__ -fPIC pic.cpp -o pic 2> log; check 30-undef $? 0
printf '#if defined __cpp_exceptions || defined __cpp_rtti || defined __cpp_char8_t || defined __cpp_lib_char8_t\n#error on\n#endif\nconst char* s = u8"a"; int f() { return s[0] - 97; }\n' > off.cpp
printf '#if !defined __cpp_exceptions || !defined __cpp_rtti || !defined __cpp_char8_t\n#error off\n#endif\nint f(); const char8_t* t = u8"a"; int main() { return f() + t[0] - 97; }\n' > on.cpp
"$cc" -std=c++20 -fno-exceptions -fno-rtti -fno-char8_t -c off.cpp -o off.o 2> log; "$cc" -std=c++20 -c on.cpp -o on.o 2>> log
"$cc" off.o on.o -o mixed 2>> log && ./mixed; check 72-objects $? 0
"$cc" on.o off.o -o mixed 2>> log && ./mixed; check 72-objects-swapped $? 0
printf '#pragma once\n#warning in the first header\nstatic inline int one(void) { int unused1; return 1; }\n' > h1.h
printf '#pragma once\nstatic inline int two(void) { int unused2; return 2; }\n' > h2.h
printf '#include "h1.h"\n#include "h2.h"\nint part(int x) { switch (x) { case 5 ... 1: return 9; } return one() + two(); }\n' > part.c
printf '#include "h2.h"\nint part(int); int main(void) { return part(1) - one_more(); }\n' | sed 's/one_more()/two() - 1/' > whole.c
"$cc" -Wall -c part.c -o part.o 2> log; check 73-compile "$(grep -c warning: log)" 4
"$cc" -Wall --color=never part.o whole.c -o whole 2> log; check 73-link "$(grep -c warning: log) $(grep -c 'warning:.*unused2' log)" "1 1"
echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
