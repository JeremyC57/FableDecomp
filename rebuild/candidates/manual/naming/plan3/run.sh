#!/bin/bash
# run.sh: re-run every PLAN3 measurement from this folder. Read-only on the repo (FABLE_ROOT, default /home/user/FableDecomp).
set -e; cd "$(dirname "$0")"; R=${FABLE_ROOT:-/home/user/FableDecomp}
python3 index_includes.py          # idx/rows.tsv, idx/hdr_includers.tsv
python3 classify.py                # out/ADDR_FAMILY.tsv, out/FAMILY_COUNTS.tsv, out/GROUPS.tsv, out/COMPONENTS.tsv (asserts the partition)
python3 kits.py > out/kits.log     # kits/*.tsv, out/SWEEP_KITS.tsv, out/KIT_QUEUE.tsv, FAMILIES.tsv, out/MODEL.txt
python3 landtimes.py ${LANDQ:-../landq.log} > out/landtimes.txt || true
python3 landfit.py ${LANDQ:-../landq.log} > out/landfit.txt
cat out/MODEL.txt; tail -1 out/landfit.txt
