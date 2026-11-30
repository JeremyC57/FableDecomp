#!/usr/bin/env bash
# probe524.sh <src.cpp> <addr> [tag]: one VC7.1 compile (cc.py, /O2 /Oy /W3) into work/probe/<addr><tag>.obj, then the defined externals
# (llvm-nm) and pk_all --leaf=<the source's // Leaf:> (the `# leaf` line grades the leaf against retail). No bytes printed.
: ${S:?}; W=$S/w22/agentNF526; src=$1; a=$2; t=${3:-}; mkdir -p $W/work/probe; o=$W/work/probe/$a$t.obj
source $S/wine/env.sh >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1
timeout 900 python3 $W/tools/cc.py $src $o | grep -v "^$" | grep -iv "^RC 0$" | head -15
leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $src)
echo "DEF: $(llvm-nm $o 2>/dev/null | awk '$2 ~ /^[TDBR]$/ {print $3}' | tr '\n' ' ')"
echo "UND: $(llvm-nm $o 2>/dev/null | awk '$1=="U" {print $2}' | tr '\n' ' ')"
timeout 900 python3 -I -B $W/tools/hp27_pk_all.py $o $a --leaf=$leaf 2>&1 | grep -v "^$" | head -12
