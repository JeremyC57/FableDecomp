source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/pk1; K=C_PKTABLES_1; T=$L/v12/kt; H=$(ls -d $T/head_*)
ls $D/src/*.cpp | sed 's/.*\///;s/.cpp//' > $D/all.lst; cp $D/all.lst $L/v12/$K.lst; source $D/links.sh; bash $D/all.sh > $L/pm/pk1_all.log 2>&1; grep -v "EQUAL.*\[\]" $L/pm/pk1_all.log | cut -c1-200
bash $D/compold.sh $(cat $D/all.lst) 2>&1 | grep -v " ok "; (cd $W; bash $L/t/whoinc_rows.sh $D/all.lst </dev/null) > $L/pm/pk1_inc.txt
bash $D/hand.sh $D/all.lst > $D/hand.tsv 2> $L/pm/pk1_hand.err; tail -n1 $L/pm/pk1_hand.err; python3 $L/t/xhand.py $D/obj_old $D/obj $D/hand.tsv $D/all.lst write; python3 $D/mkhand.py; cat $D/hand_extra.tsv 2>/dev/null >> $D/hand2.tsv; python3 $L/v12/ui/mkkt.py $K $D/hand2.tsv; python3 $D/desc.py
E=; NW=; for h in $(cd $D/inc; ls */*.h); do [ -f $H/rebuild/include/$h ] && E="$E $h" || NW="$NW $h"; done; echo "edited:$E"; echo "new:$NW"; echo "$D/inc$NW" > $L/k/$K/newhdr.txt
bash $L/t/mkpatch2.sh $K $D/all.lst $D $E | tail -n 1
for a in $(ls $D/flags); do printf '%s\t=flags\t-\t/O2 /Oy /W3 %s\n' $a "$(cat $D/flags/$a)"; done > $L/k/$K.spec.tsv; cat $D/names.tsv >> $L/k/$K.spec.tsv 2>/dev/null
bash $L/t/ktree.sh $K; for h in $NW; do mkdir -p $(dirname $T/$K/rebuild/include/$h); cp $D/inc/$h $T/$K/rebuild/include/$h; done
flock $S/lanes/trial.lock nice -n 19 python3 $L/t/ktrial.py $K $L/v12/$K.lst; flock $S/lanes/trial.lock bash $L/t/kchecks.sh $K $L/v12/$K.lst; echo PKEND
