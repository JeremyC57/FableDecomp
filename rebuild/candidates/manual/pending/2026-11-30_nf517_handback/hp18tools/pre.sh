#!/usr/bin/env bash
# pre.sh <log> <inc> <file...>: clang -fsyntax-only precheck (NOWCHAR) of each file against include tree <inc>; PASS|FAIL|TOOLCHAIN_ONLY lines.
S=${S:?}; log=$1; inc=$2; shift 2
for f in "$@"; do
  e=$(clang -x c++ --target=i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -Xclang -fno-wchar \
      -I$inc -idirafter /home/user/FableDecomp/rebuild/include -isystem $S/wine/vc71/include -fsyntax-only "$f" 2>&1 | grep ' error: ' | head -3)
  if [ -z "$e" ]; then echo "PASS $f" >> $log
  elif ! echo "$e" | grep -v "$S/wine/vc71/include" | grep -q .; then echo "TOOLCHAIN_ONLY $f $(echo $e | head -c 200)" >> $log
  else echo "FAIL $f $(echo "$e" | head -1 | head -c 300)" >> $log; fi
done
echo PRE_DONE >> $log
