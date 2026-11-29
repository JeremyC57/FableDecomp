#!/usr/bin/env bash
# trackdry501.sh <name> <HAND_TABLE_CHANGES.tsv...>: table-only tracker dry run on the CURRENT working tree (git-free tracker/ns501.py).
# overlay work/ovl_<name>/rebuild/oracles/reloc_bindings.tsv = the repo table with each file applied in order (apply_table.py with
# FABLE_ROOT = the overlay, never the repo), then the tracker on the overlay -> work/trk_<name>/rec.json, compared with work/trk_pre.
# Launch with nohup; check with kill -0.
: ${S:?}; W=$S/w22/agentNF501; R=/home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1
n=$1; shift; O=$W/work/ovl_$n
python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $W $O >/dev/null 2>&1
mkdir -p $O/rebuild/oracles; cp $R/rebuild/oracles/reloc_bindings.tsv $O/rebuild/oracles/
for f in "$@"; do FABLE_ROOT=$O python3 ${APPLY:-$R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py} $f >> $W/work/apply_$n.log 2>&1; echo "apply $f rc=$?" >> $W/work/apply_$n.log; done
awk -F'\t' 'NF!=3' $O/rebuild/oracles/reloc_bindings.tsv | head -3 >> $W/work/apply_$n.log
bash $W/tracker/run_trk.sh $n $O
python3 $W/tracker/trkcmp.py $W/work/trk_pre/rec.json $W/work/trk_$n/rec.json > $W/work/trkcmp_$n.txt
echo done > $W/work/trackdry_$n.done
