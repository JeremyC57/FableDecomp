#!/usr/bin/env bash
# trk_F3Vnd.sh (NF510): F3V without any descriptive line at 0x00C89BE0 (the _FtoL@8 line dropped, no replacement): B2 = rows, no rule;
# C2 = rows + rule + file_statics line; P2 = C2 + the planted non-listed shared name (0x00C8BEE0 Leaf @ov_read@28). Compares A -> X.
: ${S:?}; W=$S/w22/agentNF510; cd $W; export PYTHONDONTWRITEBYTECODE=1; CLEAN=/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py
for d in ovl_F3Vnd ovl_F3Vndp; do python3 $CLEAN $W $W/work/$d > /dev/null 2>&1; done
python3 tracker/mkovl509.py work/ovl_F3Vnd batches/F3V/CATALOG.tsv $W/work/F3Vnd > work/mkovl_F3Vnd.log 2>&1
cp batches/F3V/FILE_STATICS.tsv work/ovl_F3Vnd/rebuild/oracles/file_statics.tsv; cp -r work/ovl_F3Vnd work/ovl_F3Vndp
sed 's|^// Leaf: @ov_read_float@16$|// Leaf: @ov_read@28|' batches/F3V/rows/00c8bee0.cpp > work/ovl_F3Vndp/rebuild/src/compiled/00/c8/libvorbis_ovreadfloat_00c8bee0.cpp
bash tracker/run_trk.sh F3V_B2 $W/work/ovl_F3Vnd $W/tracker/ns510.py
bash tracker/run_trk.sh F3V_C2 $W/work/ovl_F3Vnd $W/tracker/ns510p.py
bash tracker/run_trk.sh F3V_P2 $W/work/ovl_F3Vndp $W/tracker/ns510p.py
for x in F3V_B2 F3V_C2 F3V_P2; do python3 tracker/trkcmp.py work/trk_F3V_A/rec.json work/trk_$x/rec.json > tracker/compare/trkcmp_$x.txt; done
echo done > work/trk_F3Vnd.done
