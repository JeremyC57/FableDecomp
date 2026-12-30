# rd1.sh: the readers of one changed header (rows of out/inc1.txt) with the switches off
source SCRATCH/lanes/CD2/ht.sh >/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; A=$L/nt2; cd $L/tree
nice -n 15 python3 tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $L/tree/rebuild/include $A/t/rebuild/include $A/out/eq1.tsv $A/out/inc1.txt | tail -1 | cut -c1-200; echo "rows that differ: $(cut -f1 $A/out/eq1.tsv | sort -u | tr '\n' ' ')"; echo RD1DONE
