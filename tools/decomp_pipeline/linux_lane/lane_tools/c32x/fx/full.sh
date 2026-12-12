#!/bin/bash
# full.sh <run...>: the whole in-place pipeline per run: grade head, grade new, results, pk, gates + tracker sim, gained, inplace.
# Then by hand: work/tabdiff.py <run> -> TABLE_CHANGES.tsv, CATALOG / DESCRIPTIVE changes, and fx/rungates.sh <run> again.
C=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd); source $C/env.sh
[ $# -ge 1 ] || { sed -n 2,3p "$0"; exit 2; }
for r in "$@"; do R=$A/runs/$r
  bash $C/fx/grade.sh $r head; bash $C/fx/grade.sh $r new; python3 $C/fx/results.py $r; bash $C/fx/pk.sh $r; bash $C/fx/rungates.sh $r
  { for a in $(cat $R/rows.txt); do echo "== $a"; python3 $C/fx/gained.py $R/evidence/PKLAND_new_$a.tsv $R/evidence/PKLAND_head_$a.tsv; done; } > $R/evidence/GAINED.txt 2>&1
  python3 $C/fx/inplace.py $r; echo "gained: $(grep -h 'holds' $R/evidence/GAINED.txt | sort | uniq -c | tr '\n' ' ')"
done
echo done
