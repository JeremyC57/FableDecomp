#!/bin/bash
# mkrun.sh <run> <addr...>: evidence for NEW rows (Codex pass 32 rows not in the catalog) in $A/work/run_<run>:
#   payload.json oracle.tsv rows_info.tsv rows.txt   tools/gp.py ($A/ovr/<addr>_test.cpp ports win over Codex's tests)
#   grade.log + lvw/ (strict: LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1)   grade_ns.log + lvw_ns/ (plain)
#   gates.tsv pairs/ defs/      tools/gates.py on the strict objects
#   link.out link/<addr>.txt    tools/linkdup.sh (landed definers compiled from HEAD, deflink)
#   vt.out vt_<addr>.txt        vtgate2.py for rows whose object defines a vftable
#   pk/<addr>.tsv pk.out        pk_all on each strict object (--tsv --merge-anon --fold-eg)
#   objcheck9.txt               objcheck9.py (leaf + PDB, every external bound / landed / PDB)
#   moves.tsv                   tools/trksim2.sh (the rows added to the catalog; their own increment)
# Then tools/mkfiles.py <run> writes the hand-back folder $A/runs/<run>. Needs FABLE_EXE for the oracle of uncatalogued rows.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh; c32_lane
[ $# -ge 2 ] || { sed -n 2,13p "$0"; exit 2; }
r=$1; shift; K=$A/work/run_$r; rm -rf $K; mkdir -p $K
# C32X_OVL="rel=src ...": grade in a shadow of the worktree with those files overlaid (e.g. an in-place run's header change,
# rebuild/include/libpk/X.h=$A/runs/<run>/include/libpk/X.h), so the new rows compile against the header they will land with.
if [ -n "$C32X_OVL" ]; then python3 $C/tools/mkshadow.py $K/sbx $W $C32X_OVL > /dev/null; W=$K/sbx; export W FABLE_ROOT=$K/sbx; fi
python3 $C/tools/gp.py $K "$@" | tail -1
for g in st ns; do
  if [ $g = st ]; then D=$K/lvw; Lg=$K/grade.log; SE="LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1"; else D=$K/lvw_ns; Lg=$K/grade_ns.log; SE=; fi
  (cd $W && env $SE LANDVERIFY_WORK=$D timeout ${C32X_GRADE_TIMEOUT:-5400} python3 -u $C/tools/vgrade.py $K/payload.json $K/oracle.tsv) > $Lg 2>&1; echo "EXIT $?" >> $Lg
  echo "grade $g: $(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) ' $Lg) match of $(wc -l < $K/rows.txt)"
done
(cd $W && python3 $C/tools/gates.py $K > $K/gates.out 2>&1)
bash $C/tools/linkdup.sh $K $(cat $K/rows.txt) > /dev/null 2>&1; cat $K/link.out
: > $K/vt.out; mkdir -p $K/pk; : > $K/pk.out
for a in $(cat $K/rows.txt); do o=$(c32_obj $K/lvw $a); [ -z "$o" ] && continue
  if cut -f1 $K/defs/$a.tsv | grep -q '^??_7'; then (cd $W && W=$W python3 $LT/coordinator/vtgate2.py $o > $K/vt_$a.txt 2>&1); echo "$a $(tail -1 $K/vt_$a.txt)" >> $K/vt.out; fi
  leaf=$(python3 -c "import json,sys; print({e['address']:e['leaf'] for e in json.load(open(sys.argv[1]))['result']['authored']}[sys.argv[2]])" $K/payload.json $a)
  (cd $W && timeout 900 python3 -I -B $LT/pk_all/pk_all.py $o $a --leaf=$leaf --tsv --merge-anon --fold-eg > $K/pk/$a.tsv 2>&1)
  echo "$a $(grep -v '^#' $K/pk/$a.tsv | cut -f1 | sort | uniq -c | tr -s ' ' | tr '\n' ' ') $(grep -c '^# leaf' $K/pk/$a.tsv)leaf" >> $K/pk.out
done
(cd $W && python3 $LT/coordinator/objcheck9.py $K/payload.json $K/lvw > $K/objcheck9.txt 2>&1)
TAG=$r bash $C/tools/trksim2.sh $K $K/moves.tsv $(cat $K/rows.txt) > $K/trk.out 2>&1
echo "== $r"; cut -f1-3,5,6,8-11 $K/gates.tsv | cut -c1-220; cat $K/vt.out $K/pk.out; tail -2 $K/objcheck9.txt; cut -c1-160 $K/moves.tsv
