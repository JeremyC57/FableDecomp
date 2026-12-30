# ct2.sh KIT DIR: calltgt.sh on the built objects (st4b/lv) and stagecheck.sh of the whole kit
S=SCRATCH; L=$S/lanes/CD2; K=$1; D=$2; rm -rf $D/ct2; mkdir -p $D/ct2/n $D/ct2/h
for r in $(cat $L/in/$K/rows.txt); do cp $L/st4b_$K/lv/${r:0:2}/${r:2:2}/$r/$r.obj $D/ct2/n/ || echo "no object $r"; cp $D/obj/h/$r.obj $D/ct2/h/; done
find $D/ct2/n -name "*.obj" ! -newer $D/base.txt | sed 's/^/OLD /'
bash $S/research/calltgt.sh $K $D/ct2/n $D/ct2/h $L/in/$K/rows.txt $D/names.tsv 2>&1 | tail -8 | cut -c1-300
exec 8>$S/lanes/trial4.lock; flock 8; nice -n 19 bash $S/research/stagecheck.sh $K 60 2>&1 | grep -v 'NONAME	' | tail -6 | cut -c1-300
