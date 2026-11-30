#!/usr/bin/env bash
# trackdry508.sh (NF508: ns508.py). trackdry504.sh <name> <overlay>: per-address tracker dry run, back to back on one tree: A = tree tracker no overlay, B = same tracker +
# overlay (catalog lines first, then rows / SELF_SYMBOLS / TABLE_CHANGES / DATUM_WITNESSES / EINIT_THUNKS: tracker/mkovl504.py); trkcmp A->B.
: ${S:?}; W=$S/w22/agentNF511; cd $W; export PYTHONDONTWRITEBYTECODE=1
bash tracker/run_trk.sh $1_A "" $W/tracker/ns508.py
bash tracker/run_trk.sh $1_B $2 $W/tracker/ns508.py
mkdir -p tracker/compare; python3 tracker/trkcmp.py work/trk_$1_A/rec.json work/trk_$1_B/rec.json > tracker/compare/trkcmp_$1.txt
echo done > work/trackdry_$1.done
