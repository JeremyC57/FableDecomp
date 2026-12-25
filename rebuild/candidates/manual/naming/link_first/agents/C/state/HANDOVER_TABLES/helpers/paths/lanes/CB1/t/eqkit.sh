#!/bin/bash
# eqkit.sh KIT... : in headtree, for each kit patch: apply, compile, compare every row's own function with Fable.exe (bytes.py), revert
export MW=$W; export W=$L/headtree FABLE_ROOT=$L/headtree FABLE_REPO=$L/headtree; cd $W
for k in "$@"; do
  git diff --quiet || { echo "headtree not clean"; exit 1; }
  git apply --whitespace=nowarn $L/k/$k.patch || exit 1
  R=$(git status --porcelain -- rebuild/src/compiled | grep -o '_[0-9a-f]\{8\}\.cpp' | tr -d '_.cp' | sort); R=$(git status --porcelain -- rebuild/src/compiled | sed -n 's/.*_\([0-9a-f]\{8\}\)\.cpp$/\1/p' | sort)
  for a in $R; do rm -f $L/obj/$a.new.obj; done
  nice -n 10 python3 $L/t/scan.py --swap $R > $L/scan_$k.txt 2>&1
  A=$(python3 - $R <<'P'
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
for a in sys.argv[1:]:
    m=re.search(r'^// Leaf:[ \t]*(\S+)',open(W+'/'+src(a),errors='replace').read(),re.M); l=m[1] if m else ''
    if not (l.startswith('_$E') or (l.startswith('?') and l.count('@')>1)): l=(pairs(a) or ('','',[]))[1]
    print(a+':'+l)
P
)
  echo "== $k rows $(echo $R | wc -w) compile errors $(grep -c '^    CC\|HEAD_CC' $L/scan_$k.txt) gained $(grep -c GAINED $L/scan_$k.txt)"; python3 $L/t/bytes.py $A
  git checkout -q -- .; git clean -fdq rebuild/include
done
