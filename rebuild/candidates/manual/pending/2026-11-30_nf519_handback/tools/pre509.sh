#!/usr/bin/env bash
# pre509.sh (pre500 with PRE_INC prepended to the repo include, not replacing it)
# pre500.sh (pre481 + PRE_INC: the include root, e.g. a sandbox whose rebuild/include/../src/compiled holds a new owner)
# pre481.sh <log> <file...>: clang -fsyntax-only precheck (NOWCHAR, NF438 flags) of each file; one line per file: PASS|FAIL <file> <first error>
# Errors only inside VC7.1 toolchain headers are marked TOOLCHAIN_ONLY (ruling D1: a cl /Zs pass then counts).
S=${S:?}; R=/home/user/FableDecomp; log=$1; shift
for f in "$@"; do
  e=$(clang -x c++ --target=i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -Xclang -fno-wchar \
      ${PRE_INC:+-I$PRE_INC} -I$R/rebuild/include -isystem $S/wine/vc71/include -fsyntax-only "$f" 2>&1 | grep ' error: ' | head -3)
  if [ -z "$e" ]; then echo "PASS $f" >> $log
  elif ! echo "$e" | grep -v "$S/wine/vc71/include" | grep -q .; then echo "TOOLCHAIN_ONLY $f $(echo $e | head -c 200)" >> $log
  else echo "FAIL $f $(echo "$e" | head -1 | head -c 300)" >> $log; fi
done
echo PRE_DONE >> $log
