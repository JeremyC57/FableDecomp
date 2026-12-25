source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/pk2; K=C_PKTABLES_2; H=$(ls -d $L/v12/kt/head_*); cd $W
( exec 9>$S/lanes/trial.lock; flock 9; rm -f $D/obj/00c21f30.obj; bash $D/links.sh; bash $D/all.sh.nolock | grep -v "EQUAL.*\[\]\|C4099\|see decl"; bash $D/compold.sh $(cat $D/all.lst) | grep -v " ok " )
cp $D/all.lst $L/v12/$K.lst; bash $D/hand.sh $D/all.lst > $D/hand_new.tsv 2> $D/hand.err; tail -n1 $D/hand.err; python3 $L/v12/ui/mkkt.py $K $D/hand_new.tsv
E=; NW=; for h in $(cd $D/inc; ls */*.h); do [ -f $H/rebuild/include/$h ] && E="$E $h" || NW="$NW $h"; done; echo "edited:$E"; echo "new:$NW"; echo "$D/inc$NW" > $L/k/$K/newhdr.txt
bash $L/t/mkpatch2.sh $K $D/all.lst $D $E | tail -n 1; bash $L/t/patchfresh.sh $K | tail -n 2; python3 $L/t/thinflags.py $K $D/all.lst $D/src
python3 $L/v12/pk/desc3.py $K $D; bash $L/t/pretrial.sh $K $L/v12/$K.lst; echo RUN2END
