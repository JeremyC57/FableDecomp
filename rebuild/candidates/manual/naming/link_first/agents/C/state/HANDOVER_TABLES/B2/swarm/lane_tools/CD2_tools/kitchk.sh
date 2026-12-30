# kitchk.sh KIT LANE: readers of the kit's headers (sources and tests) and trial 6b, in wt_cd2 at LANE/commit.txt under build.lock
source SCRATCH/lanes/CD2/tools/own.sh
own SCRATCH/lanes/CD2/$2/out SCRATCH/lanes/CD2/$2/offt
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh; export S L FABLE_EXE; K=$1; A=$L/$2; C=$(cat $A/commit.txt)
exec 7>$S/lanes/build.lock; flock 7; cd $S/wt_cd2 || exit 1; [ -z "$(git status --short)" ] || { echo "tree not clean"; exit 1; }; git checkout -q --detach $C; git log -1 --oneline | cat
INCW=$S/wt_cd2 python3 $L/tools/inctest.py $L/in/$K/hdr /dev/null $A/out/incall.txt
T=$A/offt; rm -rf $T/rebuild/include; mkdir -p $T/rebuild; cp -r rebuild/include $T/rebuild/include; if [ -s $L/in/$K/HDRPATH ]; then while IFS=$'\t' read -r h q; do cp $L/in/$K/hdr/$h $T/rebuild/include/$q; done < $L/in/$K/HDRPATH; else cp $L/in/$K/hdr/*.h $T/rebuild/include/engine/; fi
nice -n 15 python3 $LT/lane_merge/equiv_check.py rebuild/include $T/rebuild/include $A/out/eq.tsv $A/out/incall.txt | tail -1 | cut -c1-24; echo "rows that differ: $(cut -f1 $A/out/eq.tsv | sort -u | tr '\n' ' ')"
bash $S/research/censuscheck.sh $S/wt_cd2 | tail -1
bash $A/chk.sh 2>&1 | tail -16 | cut -c1-330; echo KITCHKDONE
