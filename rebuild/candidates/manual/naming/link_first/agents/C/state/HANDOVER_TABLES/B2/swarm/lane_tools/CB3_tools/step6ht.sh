# step6ht.sh KIT: gate step 6 on b/KIT in the frozen tree ht with the kit's sources laid over, restored after
[ "$(readlink -f SCRATCH/lanes/CB3/ht)" = "$(readlink -f SCRATCH/wt_cb3_t)" ] || { echo 'STOP: ht does not lead into wt_cb3_t'; exit 1; }   # OWN TREE ONLY (2026-12-27): this script writes through ht
source SCRATCH/lanes/CB3/ht.sh; K=$1; cd $L/ht; B=$L/nv/s6bak_$K; mkdir -p $B
(cd $KITS/$K/stage; find rebuild/src rebuild/include -type f) > $B.lst
while read f; do mkdir -p $B/$(dirname $f); [ -f $f ] && cp $f $B/$f; cp $KITS/$K/stage/$f $f; done < $B.lst
bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1; cat $L/$K.step6.txt
while read f; do if [ -f $B/$f ]; then cp $B/$f $f; else rm -f $L/ht/$f; fi; done < $B.lst
[ -s $L/b/$K/VT_ACCEPT.tsv ] && cp $L/b/$K/VT_ACCEPT.tsv $KITS/$K/
