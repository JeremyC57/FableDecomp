# batch_template.sh: the R56-2 new-row recipe. Usage: S=... L=<landing dir> P=<oracle prefix> RUNS="nS1 nS2" bash batch_template.sh
source $S/wine/env.sh >/dev/null 2>&1; cd "$(git -C "$(dirname "$0")" rev-parse --show-toplevel)"; T=tools/decomp_pipeline/linux_lane/lane_tools; AT=$T/naming_batch/apply_table.py; SS=rebuild/oracles/self_symbols.tsv
for r in $RUNS; do R=$L/$r; echo "== $r"
 tail -n +2 $R/rows.tsv | while IFS=$'\t' read a mod name len; do grep -qP "^$a\t" rebuild/manifest/functions.tsv || printf '%s\t%s::%s\t%s\tunknown\tundefined\t0\t\t0\t\t\tdiscovered\tfunction_partition\t\t\t\t\t\t\t\n' $a "$mod" "$name" "$mod" >> rebuild/manifest/functions.tsv; done
 PJ=$R/payload.json; python3 $T/chunk_pool/fixmove.py $PJ | tail -1; python3 $T/naming/keypayload.py $PJ | tail -1
 LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$L/vw_$r timeout 3000 python3 -u $T/vland.py $PJ $S/batch/${P}${r}_oracle.tsv --land > $L/vland_$r.log 2>&1; echo "vland rc=$?"
 grep -E 'WINS|LOSSES|LANDED' $L/vland_$r.log | cut -c1-120
 tail -n +2 $R/SELF_SYMBOLS.tsv | while IFS= read -r line; do a=${line%%$'\t'*}; grep -qP "^$a\t" $SS || echo "$line" >> $SS; done
 python3 $AT $R/TABLE_CHANGES.tsv 2>&1 | tail -2 | tr '\n' ' '; echo
 python3 $T/coordinator/objcheck9.py $PJ $L/vw_$r > $L/objcheck9_$r.txt 2>&1; tail -1 $L/objcheck9_$r.txt
done
python3 $T/coordinator/bindings_multi_check.py rebuild/oracles/reloc_bindings.tsv | tail -1
echo BATCHDONE
