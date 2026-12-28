S=SCRATCH; T=$S/swarm/copiesonly_test
for d in $T/p*/; do t=$S/wt_cb3_t; [[ $d == *p[567]_* ]] && t=$S/lanes/CD2/tree; c="$d/cat.tsv"; [ -f "$c" ] || c=-; echo "== $(basename "$d")"; python3 $S/swarm/copiesonly.py "$d/rows.txt" "$d/head" "$d/src" "$d/h" "$d/n" "$c" $T/tests.tsv --tables $t "$@" 2>/dev/null; done
