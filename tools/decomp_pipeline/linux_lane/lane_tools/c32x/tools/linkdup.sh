#!/bin/bash
# linkdup.sh <workdir> [addr...]: link check of row objects against their landed definers. Compiles (recheck.py + tools/vgrade.py, into
# <workdir>/def) the landed rows named in <workdir>/defs/<addr>.definers.tsv (tools/gates.py), then tools/deflink.py on each row object
# (<workdir>/lvw) plus its definers' objects -> <workdir>/link/<addr>.txt. Prints `<addr> definers=<n> no_object=<m> own_dups=<k>`.
# Default addresses: the MATCH / RELOCATION_MATCH rows of <workdir>/gates.tsv. Objects already compiled by an earlier run (any
# $A/work/*/def/lvw, $A/x/defobj) are reused; a definer that grades but leaves no object (e.g. NO_SWEEP) counts as no_object:
# compile it by hand with fx/cc.sh into $A/x/defobj/<addr>.obj and re-run.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -ge 1 ] || { sed -n 2,8p "$0"; exit 2; }
K=$(realpath $1); shift; mkdir -p $K/link $K/def
L=${@:-$(tail -n +2 $K/gates.tsv | awk -F'\t' '$2~/MATCH/{print $1}')}
defobj(){ for p in $A/x/defobj $K/def/lvw $A/work/*/def/lvw; do x=$(find $p -name "$1.obj" 2>/dev/null | head -1); [ -n "$x" ] && { echo $x; return; }; done; }
for a in $L; do cat $K/defs/$a.definers.tsv 2>/dev/null; done > $K/link/definers.tsv
miss=""; for d in $(cut -f2 $K/link/definers.tsv | sort -u); do [ -z "$(defobj $d)" ] && miss="$miss $d"; done
echo "definers: $(cut -f2 $K/link/definers.tsv | sort -u | wc -l), to compile: $(echo $miss | wc -w)"
if [ -n "$miss" ]; then (cd $W && python3 $LT/recheck.py $K/def $miss > $K/def/recheck.log 2>&1)
  rm -rf $K/def/lvw; (cd $W && env LANDVERIFY_WORK=$K/def/lvw timeout ${C32X_GRADE_TIMEOUT:-5400} python3 -u $C/tools/vgrade.py $K/def/payload.json $K/def/oracle.tsv --recheck-landed > $K/def/grade.log 2>&1); fi
for a in $L; do o=$(c32_obj $K/lvw $a); objs=""; nob=0
  for d in $(awk -F'\t' -v a=$a '$1==a{print $2}' $K/link/definers.tsv | sort -u); do x=$(defobj $d); [ -n "$x" ] && objs="$objs $x" || { nob=$((nob+1)); echo "$a definer $d: no object"; }; done
  python3 $C/tools/deflink.py $o $objs > $K/link/$a.txt 2>&1
  echo "$a definers=$(echo $objs | wc -w) no_object=$nob own_dups=$(grep '^DUP' $K/link/$a.txt | grep -c "$a.obj")"; grep "^DUP" $K/link/$a.txt | grep "$a.obj" | head -5 | cut -c1-250
done | tee $K/link.out
