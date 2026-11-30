#!/usr/bin/env bash
# trk_F3V_C3.sh (NF510): the F3V tracker compares (R506-2 admitted-list rule) and the C3 dry run, serially, never beside a compile.
#   A  tree, ns510 (no rule, no overlay)          B  F3V rows + catalog lines first, ns510 (no rule)
#   C  F3V + rule + file_statics line (ns510p)    D  rule + the line, no rows (rule alone)
#   E  F3V + rule + the line with a wrong hash    F  C + a planted non-listed shared name (0x00C8BEE0's Leaf set to @ov_read@28)
#   G  C3 rows (ns510)                            (compares: tracker/compare/trkcmp_<X>.txt, A -> X)
: ${S:?}; W=$S/w22/agentNF521; cd $W; export PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
python3 tracker/mkns502.py tracker/ns510.py > work/mkns_F3V.log 2>&1; python3 tracker/filestatic510.py tracker/ns510.py tracker/ns510p.py >> work/mkns_F3V.log 2>&1
for d in ovl_F3V ovl_F3Vrule ovl_F3Vbad ovl_F3Vplant ovl_C3; do python3 $CLEAN $W $W/work/$d > /dev/null 2>&1; done
python3 tracker/mkovl509.py work/ovl_F3V batches/F3V/CATALOG.tsv $W/batches/F3V > work/mkovl_F3V.log 2>&1
cp -r work/ovl_F3V work/ovl_F3Vbad; cp -r work/ovl_F3V work/ovl_F3Vplant
cp batches/F3V/FILE_STATICS.tsv work/ovl_F3V/rebuild/oracles/file_statics.tsv
cp batches/F3V/FILE_STATICS.tsv work/ovl_F3Vplant/rebuild/oracles/file_statics.tsv
sed 's/\t[0-9a-f]\{40\}\t/\t0000000000000000000000000000000000000000\t/' batches/F3V/FILE_STATICS.tsv > work/ovl_F3Vbad/rebuild/oracles/file_statics.tsv
mkdir -p work/ovl_F3Vrule/rebuild/oracles; cp batches/F3V/FILE_STATICS.tsv work/ovl_F3Vrule/rebuild/oracles/file_statics.tsv
mkdir -p work/ovl_F3Vplant/rebuild/src/compiled/00/c8
sed 's|^// Leaf: @ov_read_float@16$|// Leaf: @ov_read@28|' batches/F3V/rows/00c8bee0.cpp > work/ovl_F3Vplant/rebuild/src/compiled/00/c8/libvorbis_ovreadfloat_00c8bee0.cpp
python3 tracker/mkovl509.py work/ovl_C3 - $W/batches/C3 > work/mkovl_C3.log 2>&1
mkdir -p tracker/compare
bash tracker/run_trk.sh F3V_A "" $W/tracker/ns510.py
bash tracker/run_trk.sh F3V_B $W/work/ovl_F3V $W/tracker/ns510.py
bash tracker/run_trk.sh F3V_C $W/work/ovl_F3V $W/tracker/ns510p.py
bash tracker/run_trk.sh F3V_D $W/work/ovl_F3Vrule $W/tracker/ns510p.py
bash tracker/run_trk.sh F3V_E $W/work/ovl_F3Vbad $W/tracker/ns510p.py
bash tracker/run_trk.sh F3V_F $W/work/ovl_F3Vplant $W/tracker/ns510p.py
bash tracker/run_trk.sh C3_B $W/work/ovl_C3 $W/tracker/ns510.py
for x in F3V_B F3V_C F3V_D F3V_E F3V_F C3_B; do python3 tracker/trkcmp.py work/trk_F3V_A/rec.json work/trk_$x/rec.json > tracker/compare/trkcmp_$x.txt; done
echo done > work/trk_F3V_C3.done
