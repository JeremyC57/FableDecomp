#!/usr/bin/env bash
# lay511.sh <src> <out> <class...>: R484-1 direct clang MS-ABI record layout of the named classes in a row text (lay510's form, class
# list as arguments): the text plus one sizeof use per class, -fdump-record-layouts, only the named classes' dumps kept.
: ${S:?}; R=/home/user/FableDecomp; src=$1; out=$2; shift 2; t=$(mktemp -p $S/w22/agentNF515/work lay511_XXXX.cpp)
cat "$src" > $t; i=0; pat=""; for c in "$@"; do i=$((i+1)); printf '\ntypedef char z511_%d[sizeof(%s)];\n' $i "$c" >> $t; pat="$pat|$c"; done; pat=${pat#|}
clang++ -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -fsyntax-only -w -Xclang -fno-wchar \
  -I$R/rebuild/include -isystem $S/wine/vc71/include -Xclang -fdump-record-layouts $t 2>&1 | awk -v P="^(class|struct) ($pat)\$" '/\*\*\* Dumping AST Record Layout/{p=0} { if (match($0, /(class|struct) [A-Za-z_0-9<>:, ]+$/)) { s=substr($0, RSTART); if (s ~ P) p=1 } } p' > "$out"
echo "$t" >> "$out.tmpname"
