#!/bin/bash
# ccpair.sh <outdir> <addr>=<old.cpp>,<new.cpp> ...: compile both sources of each pair the grader's way (fx/cc.py; the flags of
# each file's own `// Flags:` line, else the base flags) and compare the function with work/objcmp.py (leaf = each file's
# `// Leaf:` symbol; the old one's is HEAD's self_symbols.tsv symbol when it has one). No oracle needed: the old object is HEAD's, the new one the respell. Writes <outdir>/<addr>.{old,new}.obj,
# <outdir>/<addr>.cc.log and a summary <outdir>/SUMMARY.txt (one `addr verdict ...` block per pair). Wine output goes to files only.
# A truncated new `// Leaf:` (no closing Z) that prefixes HEAD's self_symbols symbol resolves to that symbol.
# NOCC=1 reuses existing objects (compare only).
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -ge 2 ] || { sed -n 2,5p "$0"; exit 2; }
O=$(realpath -m $1); shift; mkdir -p $O; : > $O/SUMMARY.txt
flags() { grep -m1 '^// Flags:' "$1" | sed 's#^// Flags:##'; }
leaf() { grep -m1 '^// Leaf:' "$1" | sed 's#^// Leaf: *##; s# .*##'; }
# the old object's symbol: self_symbols.tsv (HEAD's graded symbol) for the address, else the old file's // Leaf:
oldsym() { awk -F'\t' -v a="$1" '$1==a && $2!=""{print $2; exit}' $W/rebuild/oracles/self_symbols.tsv; }
for p in "$@"; do
  a=${p%%=*}; f=${p#*=}; old=${f%%,*}; new=${f#*,}
  [ -n "$NOCC" ] && [ -s $O/$a.old.obj ] && [ -s $O/$a.new.obj ] || { python3 -I $C/fx/cc.py "$old" $O/$a.old.obj $(flags "$old"); python3 -I $C/fx/cc.py "$new" $O/$a.new.obj $(flags "$new"); } > $O/$a.cc.log 2>&1 </dev/null
  { echo "== $a"; grep -i " error \|rc=[1-9]" $O/$a.cc.log | head -5
    if [ -s $O/$a.old.obj ] && [ -s $O/$a.new.obj ]; then python3 -I $C/work/objcmp.py $O/$a.old.obj $O/$a.new.obj "$(o=$(oldsym $a); echo ${o:-$(leaf "$old")})" "$(n=$(leaf "$new"); o=$(oldsym $a); case "$n" in *Z) echo "$n";; *) case "$o" in "$n"*) echo "$o";; *) echo "$n";; esac;; esac)" 2>&1; else echo "NO_OBJECT"; fi
  } >> $O/SUMMARY.txt
done
echo "done: $O/SUMMARY.txt"
