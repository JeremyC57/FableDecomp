# readers.sh: readers of the changed headers: text with HEAD + C_NSOUND_2 (x) against text with this kit's headers (t); then the rows whose text differs: own bytes and what changes in the object
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; A=$L/n3; cd $L/tree; mkdir -p $A/rd
python3 $A/rl.py; cp $A/out/readers_all.txt $A/out/incall.txt; wc -l < $A/out/incall.txt
python3 $L/tree/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py $A/x/rebuild/include $A/t/rebuild/include $A/out/eq.tsv $A/out/incall.txt | tail -2 | cut -c1-300; cut -f1 $A/out/eq.tsv | grep -o '[0-9a-f]\{8\}' > $A/rdlist.tmp; [ -d $L/n2/src ] && python3 $A/rl2.py >> $A/rdlist.tmp; sort -u $A/rdlist.tmp > $A/rdlist.txt; wc -l < $A/rdlist.txt
sort -u $A/rdlist.txt $A/thin_own.txt > $A/out/join.txt; wc -l < $A/out/join.txt; python3 $A/rdj.py; echo READERSDONE
