# close3.sh: closing checks on the built C_NCURE_6 (model nt7/fourth3.sh); needs the ticket
S=SCRATCH; L=$S/lanes/CB3; N=$L/nc6; K=C_NCURE_6; I=$L/in/$K; H=$S/wt_cb3_t; D=$S/codex_review/kits/$K; B=$L/sh2/bo_$K; source $S/wine/env.sh >/dev/null 2>&1; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
mkdir -p $N/bt; python3 $S/swarm/copiesonly.py $I/rows.txt $H $I/src $B/h $B/n - - --hand $I/HAND.tsv --retail > $N/bt/retail.tsv 2> $N/bt/retail.err; echo "retail:"; cut -f2 $N/bt/retail.tsv | sort | uniq -c; grep -v 'EQUAL' $N/bt/retail.tsv | cut -c1-300
sed "s#\$X/nv/vtp/C_NCURE_6/#$B/#;s#\$X/nc6/uc_#\$X/nc6/bt/uc_#g" $N/uc.sh > $N/bt/uc.sh; bash $N/bt/uc.sh; for k in h n; do echo "copies $k: $(grep -v '^EQUAL' $N/bt/uc_$k.out | grep -c '^[0-9a-f]\{8\}') differ"; done
mkdir -p $D/logs; cp $I/logs/* $D/logs/; cp $N/bt/retail.tsv $D/logs/retail_built.tsv
bash $S/swarm/tool/exekit.sh $K $B/n; cp $S/research/rd_$K/exe.out $D/logs/exe.txt; [ -f $S/research/rd_$K/names_here.tsv ] && cp $S/research/rd_$K/names_here.tsv $D/logs/
python3 $S/swarm/tool/inlctl.py $K | sed "s#$S/[^ ]*/##g" > $D/logs/inlctl.txt; tail -1 $D/logs/inlctl.txt; python3 $S/swarm/tool/msvcguard.py $K | tail -1
bash $L/sh2/close.sh $K > $L/sh2/close_$K.out 2>&1; cat $L/sh2/close_$K.out | cut -c1-200
bash $L/ktroot/kitcheck.sh $K $D > $N/kitcheck.out 2>&1; head -8 $N/kitcheck.out | cut -c1-200; grep -E 'STALE|BAD|SCRATCH|ASM\?|NOPDB' $N/kitcheck.out | cut -c1-200
python3 $S/swarm/readaid.py $D/stage $H > $S/swarm/state/$K.readaid.txt 2>&1; echo "readaid rc $?"; grep ACCOUNT $S/swarm/state/$K.readaid.txt; tail -3 $S/swarm/state/$K.readaid.txt | cut -c1-300
for t in namepairs twicebody volat; do echo "== $t"; python3 $S/swarm/$t.py $I $H 2>&1 | tail -8 | cut -c1-260; done
echo "== outpairs"; python3 $S/swarm/outpairs.py $I 2>&1 | tail -8 | cut -c1-260; git -C $S/wt_census log -1 --format=census:%h
echo CLOSE3DONE
