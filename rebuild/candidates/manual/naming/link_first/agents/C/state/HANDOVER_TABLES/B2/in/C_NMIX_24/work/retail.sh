# retail.sh n|h : every row's own function against Fable.exe alone (swarm/copiesonly.py --retail, exe.py, retail.sh), names from the kit's tables
source SCRATCH/lanes/CD2/nm24/env.sh; cd $X; rm -rf out/ksrc; mkdir -p out/ksrc; for a in $(cat $I/rows.txt); do s=$I/src/$a.cpp; [ -f $s ] || s=out/hsrc/$a.cpp; cp $s out/ksrc/$a.cpp; done
python3 $S/swarm/copiesonly.py $I/rows.txt $X/out/hsrc $X/out/ksrc $X/obj/n $X/obj/n - - --hand $I/HAND.tsv --tables $T --retail > out/retail.tsv 2> out/retail.err; cut -f2 out/retail.tsv | sort | uniq -c; grep -v '	EQUAL' out/retail.tsv | cut -c1-300; tail -1 out/retail.err
python3 $S/swarm/copiesonly.py $I/rows.txt $X/out/hsrc $X/out/ksrc $X/obj/h $X/obj/n $I/CATALOG_EDITS.tsv $([ -s out/tests.txt ] && echo out/tests.txt || echo -) --hand $I/HAND.tsv --tables $T > out/copiesonly.tsv 2> out/co.err; tail -1 out/co.err
D=$X/ahead/kit; rm -rf $D; cp -r $T/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K $D
python3 $S/swarm/tool/exe.py $K $D/stage $X/obj/n $I/rows.txt $D/SELF_SYMBOLS.tsv $D/TABLE_CHANGES.tsv > out/exe.txt 2>&1; echo "exe.py rc $?"; grep -v '^EQUAL' out/exe.txt | tail -5 | cut -c1-300
bash $S/swarm/tool/retail.sh $K $D/stage $X/obj/n $I/rows.txt $D/SELF_SYMBOLS.tsv $D/TABLE_CHANGES.tsv > out/retail2.txt 2>&1; echo "retail.sh rc $?"; grep -v '	EQUAL' out/retail2.txt | tail -5 | cut -c1-300
