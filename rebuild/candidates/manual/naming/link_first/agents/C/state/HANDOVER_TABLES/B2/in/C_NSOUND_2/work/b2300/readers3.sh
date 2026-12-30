# readers2.sh KIT LANE: the readers part of tools/kitchk.sh in the frozen tree, without build.lock
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; K=$1; A=$L/$2; cd $L/tree
INCW=$L/tree python3 $L/tools/inctest.py $L/in/$K/hdr /dev/null $A/out/incall.txt; wc -l < $A/out/incall.txt
nice -n 15 python3 $L/tree/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $A/x/rebuild/include $A/t/rebuild/include $A/out/eq.tsv $A/out/incall.txt | tail -1 | cut -c1-200; echo "rows that differ: $(cut -f1 $A/out/eq.tsv | sort -u | tr '\n' ' ')"; echo READERSDONE
