#!/usr/bin/env bash
# Usage: tests/run.sh <ftlc>
# tests/ok/*.cpp must compile and exit 0 at -O0 and -O3; so must tests/multi/<case>/*.cpp,
# each case one program, with its files in either order. tests/reject/*.cpp must fail to compile, with an error that
# contains the text after "// error: " on the first line. CXX=g++ tests/run.sh --check runs the same cases through
# another compiler (only whether each reject case fails, not its message).
# tests/issues/* are named after the issue in rysana-os/ftlc that they cover, and must compile and exit 0 too. A line
# "// std: <std>" there sets -std, and "// with: <args>" adds arguments, with paths from tests/issues.
set -u
shopt -s nullglob
cd "$(dirname "$0")" || exit 2
[ $# -eq 1 ] || { echo "usage: tests/run.sh <ftlc>|--check" >&2; exit 2; }
check=0 cc=$1
if [ "$1" = --check ]; then check=1 cc=${CXX:-g++}; else cc=$(cd "$OLDPWD" && realpath "$1") || exit 2; fi
export FTLC_NOCACHE=1
tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
pass=0 fail=0
bad() { echo "FAIL $1: $2"; sed 's/^/    /' "$tmp/log" | head -8; fail=$((fail + 1)); }
for f in ok/*.cpp; do
    for o in -O0 -O3; do
        if ! $cc -std=c++23 $o "$f" -o "$tmp/a.out" > "$tmp/log" 2>&1; then bad "$f $o" "does not compile"; continue; fi
        timeout 20 "$tmp/a.out" > "$tmp/log" 2>&1; code=$?
        if [ $code -ne 0 ]; then bad "$f $o" "exit code $code"; else pass=$((pass + 1)); fi
    done
done
one_issue() { # file, level: writes "ok", or what went wrong and the log, to $tmp/<file><level>
    local f=$1 o=$2 out="$tmp/$1$2" c=$cc std with
    std=$(sed -n 's,^// std: ,,p' "$f" | head -1); with=$(sed -n 's,^// with: ,,p' "$f" | head -1)
    case $f in
        *.c) std=${std:-gnu23}; [ $check = 0 ] || c=${CC:-gcc} ;;
        *) std=${std:-c++23} ;;
    esac
    if ! $c -std=$std $o -w "$f" $with -o "$out.exe" > "$out.log" 2>&1; then echo "does not compile" > "$out"; return; fi
    timeout 20 "$out.exe" > "$out.log" 2>&1; local code=$?
    if [ $code -eq 0 ]; then echo ok > "$out"; else echo "exit code $code" > "$out"; fi
}
cd issues || exit 2
for f in *.cpp *.c; do
    for o in -O0 -O3; do
        while [ "$(jobs -rp | wc -l)" -ge "$(nproc)" ]; do wait -n; done
        one_issue "$f" $o &
    done
done
wait
for f in *.cpp *.c; do
    for o in -O0 -O3; do
        if [ "$(cat "$tmp/$f$o")" = ok ]; then pass=$((pass + 1))
        else cp "$tmp/$f$o.log" "$tmp/log"; bad "issues/$f $o" "$(cat "$tmp/$f$o")"; fi
    done
done
cd ..
for d in multi/*/; do
    for order in "" -r; do
        files=$(ls "$d"*.cpp | sort $order)
        for o in -O0 -O3; do
            if ! $cc -std=c++23 $o $files -o "$tmp/a.out" > "$tmp/log" 2>&1; then bad "$d $order $o" "does not compile"; continue; fi
            timeout 20 "$tmp/a.out" > "$tmp/log" 2>&1; code=$?
            if [ $code -ne 0 ]; then bad "$d $order $o" "exit code $code"; else pass=$((pass + 1)); fi
        done
    done
done
for f in reject/*.cpp reject/*.c; do
    want=$(sed -n '1s,^// error: ,,p' "$f")
    std=c++23 c=$cc
    case $f in *.c) std=gnu23; [ $check = 0 ] || c=${CC:-gcc} ;; esac
    if $c -std=$std "$f" -o "$tmp/a.out" > "$tmp/log" 2>&1; then bad "$f" "compiles, but must not"
    elif [ $check = 0 ] && ! grep 'error:' "$tmp/log" | grep -qF -- "$want"; then bad "$f" "another error than '$want'"
    else pass=$((pass + 1)); fi
done
echo "$pass passed, $fail failed"
[ $fail -eq 0 ]
