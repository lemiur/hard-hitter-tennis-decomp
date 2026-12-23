#!/bin/bash
# as2001.sh FOLDER OUT: compile FOLDER/*.c, all of them, with the older compiler. as2001.c runs it, from the project's folder.
# It only reads the project. The sources are converted to Shift-JIS into OUT, which must be an empty folder in /tmp, and the
# compiler works there. (Compiling in place is out of the question: this compiler can't read files on a Windows drive.)
set -euo pipefail
src=$1 out=$2
case $out in /tmp/hh-as2001.??????) ;; *) echo "as2001.sh: $out is not its own folder" >&2; exit 1;; esac
[ -d "$src" ] && [ -d include ] && [ -d "$out" ] && [ -z "$(ls -A "$out")" ] || { echo "as2001.sh: wrong folders" >&2; exit 1; }
get() { sed -n "s/^ *\"$1\": *\"\([^\"]*\)\".*/\1/p" config/toolchain.json; }
compilers=${HH_COMPILERS:-$(get compilers)}; compilers=${compilers/#\~/$HOME}
cc=$compilers/$(get cc2001) as=$compilers/$(get as2001)
for f in "$cc" "$as"; do [ -x "$f" ] || { echo "compiler not found: $f (config/toolchain.json)" >&2; exit 1; }; done
export cc as out src
mkdir "$out/src" "$out/include"
convert() { mkdir -p "$out/$3/$(dirname "$2")"; iconv -f UTF-8 -t CP932 "$1/$2" > "$out/$3/$2"; }
compile() {
  u=${1%.c}; cd "$out/src" || exit 1
  "$cc" -O0 -g -G8 -I../include -S -o "$u.s" "$1" > "$u.log" 2>&1 && "$as" -g -G8 -o "$u.o" "$u.s" >> "$u.log" 2>&1 ||
    { rm -f "$u.o"; echo "$1 doesn't compile: $(grep -v warning "$u.log" | grep : | tail -1)"; }
}
export -f convert compile
(cd "$src" && find . -name '*.[ch]' -printf '%P\0') | xargs -0 -P 5 -I{} bash -c 'convert "$src" "$1" src' _ {}
(cd include && find . -name '*.h' -printf '%P\0') | xargs -0 -P 5 -I{} bash -c 'convert include "$1" include' _ {}
# this compiler has no __builtin_va_arg; the three functions with "..." differ for that
sed -i 's/^#define va_start(.*/#define va_start(ap, last) ((ap) = (void *) __builtin_next_arg(last))/
        s/^#define va_arg(.*/#define va_arg(ap, type) (((type *) (void *) ((ap) = (void *) ((char *) (ap) + 8)))[-1])/' "$out/include/library.h"
(cd "$out/src" && find . -name '*.c' -printf '%P\0') | xargs -0 -P 5 -I{} bash -c 'compile "$1"' _ {}
