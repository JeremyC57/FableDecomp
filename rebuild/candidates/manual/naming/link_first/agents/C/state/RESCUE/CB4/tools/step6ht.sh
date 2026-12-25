# step6ht.sh KIT: gate step 6 on b/KIT in the frozen tree ht with the kit's sources laid over, restored after
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/ht.sh; K=$1; cd $L/ht; B=$L/nv/s6bak_$K; mkdir -p $B
(cd $KITS/$K/stage; find rebuild/src rebuild/include -type f) > $B.lst
while read f; do mkdir -p $B/$(dirname $f); [ -f $f ] && cp $f $B/$f; cp $KITS/$K/stage/$f $f; done < $B.lst
bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1; cat $L/$K.step6.txt
while read f; do if [ -f $B/$f ]; then cp $B/$f $f; else rm -f $L/ht/$f; fi; done < $B.lst
[ -s $L/b/$K/VT_ACCEPT.tsv ] && cp $L/b/$K/VT_ACCEPT.tsv $KITS/$K/
