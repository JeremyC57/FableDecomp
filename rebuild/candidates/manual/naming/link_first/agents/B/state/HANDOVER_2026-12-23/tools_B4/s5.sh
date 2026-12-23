#!/bin/bash
# s5.sh : pk_all of step 5 (new version) over the gate objects of B_UIQUEST_1 and B_SCALARREAD_1 in the scratch tree s5; HEAD objects first, then with the kits' files over it
cd LANEROOT/p9_b4; source ../p9_b4.env; export S FABLE_EXE=/opt/fable_retail/Fable.exe FABLE_ROOT=$PWD/s5; P=$PWD/s5/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py; NH=$PWD/s5/rebuild/oracles/nohome_copies.tsv
mkdir -p s5o; rm -f s5o/*
one() { t=$1 k=$2 g=$3 a=$4; if [ $t = h ]; then o=$k/h/$a.obj; l=$(sed -n 's/^# leaf \(.*\)  source_a.*/\1/p' gate/$g/pk/pkhead_$a.tsv); else o=gate/$g/lv/${a:0:2}/${a:2:2}/$a/$a.obj; l=$(sed -n 's/^# leaf \(.*\)  source_a.*/\1/p' gate/$g/pk/pk_$a.tsv); fi
 PK_LEAF_INDEX=$PWD/s5o/idx_$t nice python3 -I -B $P $o $a "--leaf=$l" --tsv --nohome=$NH --reach-vtables > s5o/${t}_$a.tsv 2>&1; }
export -f one; export P NH
L=$(for p in k_o5:B_UIQUEST_1 k_sr:B_SCALARREAD_1; do for a in $(cat ${p%%:*}/rows.txt); do echo ${p%%:*} ${p##*:} $a; done; done)
one h k_o5 B_UIQUEST_1 $(head -1 k_o5/rows.txt | cut -d' ' -f1); echo "$L" | xargs -P 2 -L 1 bash -c 'one h $0 $1 $2'
for g in B_UIQUEST_1 B_SCALARREAD_1; do K=../codex_review/kits/$g; cp -r $K/stage/. s5/; sed 1d $K/SELF_SYMBOLS.tsv | grep . >> s5/rebuild/oracles/self_symbols.tsv; done
one n k_o5 B_UIQUEST_1 $(head -1 k_o5/rows.txt | cut -d' ' -f1); echo "$L" | xargs -P 2 -L 1 bash -c 'one n $0 $1 $2'; echo S5_END
