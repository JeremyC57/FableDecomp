# commit_c32.sh RUN SUBJECT : after land_c32.sh RUN printed LANDED_OK_C32_RUN into $S/c32land/RUN.log and $S/c32land/rec_RUN.md is written:
# batch record (README = rec, AGENT_README = the agent's), bookkeeping (c32book book), then fin.sh. Env: S, BTAG (record tag, default c32x), DAY (default today).
set -u
: "${S:?set S}"; r=$1; SUBJ=$2; C=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$C" rev-parse --show-toplevel)"
stop() { echo "CHAIN_STOP $*"; exit 1; }
grep -q "LANDED_OK_C32_$r" $S/c32land/$r.log || stop "land not ok"
[ -f $S/c32land/rec_$r.md ] || stop "no rec"
L=$S/land/C32_$r; R=$L/$r; BN=${DAY:-$(date -u +%F)}_landing_${BTAG:-c32x}_$r; B=rebuild/candidates/manual/batches/$BN
mkdir -p $B/logs; cp $S/c32land/rec_$r.md $B/README.md; cp $R/README.md $B/AGENT_README.md; [ -d $R/evidence ] && cp -r $R/evidence $B/
for f in rows.tsv rows.txt payload.json RESULTS.tsv VERDICTS.tsv SELF_SYMBOLS.tsv TABLE_CHANGES.tsv HAND_TABLE_CHANGES.tsv EXPECTED_MOVES.tsv DESCRIPTIVE_NAMES.tsv CATALOG_CHANGES.tsv BOUNDS.tsv MANIFEST_RELABEL.tsv T3_PULL.tsv NAME_FIXES.tsv DEBT.tsv; do [ -f $R/$f ] && cp $R/$f $B/; done
cp $L/batch_template.log $L/vland_$r.log $L/objcheck9_$r.txt $L/tracker.txt $L/grades.txt $B/logs/ 2>/dev/null; cp $S/c32land/$r.log $B/logs/land_c32.log
[ -z "$(find $B -size +400k)" ] || stop "record file over 400k"
python3 $C/c32book.py book $R $BN
bash $C/fin.sh "$SUBJ" "Batch record: $B/README.md." | tail -3
