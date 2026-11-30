#!/usr/bin/env bash
# lay510.sh <src> <out>: R484-1 direct clang MS-ABI record layout of CLoadingMemoryFailureHandler / CFailedAllocationHandler in a row text
# (layout505 cannot dump a destructor self; NF509's lay509 form): the text plus two sizeof uses, -fdump-record-layouts-simple.
: ${S:?}; R=/home/user/FableDecomp; t=$(mktemp -p $S/w22/agentNF528/work lay510_XXXX.cpp)
cat "$1" > $t; printf '\ntypedef char z510a[sizeof(CLoadingMemoryFailureHandler)];\ntypedef char z510b[sizeof(CFailedAllocationHandler)];\n' >> $t
clang++ -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -fsyntax-only -w -Xclang -fno-wchar \
  -I$R/rebuild/include -isystem $S/wine/vc71/include -Xclang -fdump-record-layouts $t 2>&1 | awk '/\*\*\* Dumping AST Record Layout/{p=0} /class (CLoadingMemoryFailureHandler|CFailedAllocationHandler)$/{p=1} p' > "$2"
echo "$t" >> "$2.tmpname"
