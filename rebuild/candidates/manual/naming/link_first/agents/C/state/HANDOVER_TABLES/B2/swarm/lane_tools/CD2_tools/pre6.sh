# pre6.sh DIR KIT: gate step 6 on the trial objects DIR/obj/{h,n} with in/KIT/VT_GONE.tsv; prints every row that does not pass
source SCRATCH/lanes/CD2/ht.sh; D=$1; K=$2; V=$D/vt6; rm -rf $V; mkdir -p $V; cd $W; C=$LT/coordinator; export VTG_HEAD_BINDINGS=$W/rebuild/oracles/reloc_bindings.tsv VTG_EXTRA=$D/names.tsv; G=$L/in/$K/VT_GONE.tsv; n=0
for e in $(awk -F'\t' 'NR>1{print $3}' $G | sort -u); do f=$(ls $W/rebuild/src/compiled/${e:0:2}/${e:2:2}/*_$e.cpp); python3 -I $LT/c32x/fx/cc.py $f $V/$e.obj /O2 /Oy > /dev/null 2>&1; python3 $C/vtgate2.py $V/$e.obj > $V/vt_$e.txt 2>&1; done
for a in $(cat $L/in/$K/rows.txt); do for x in h n; do cp $D/obj/$x/$a.obj $V/${x}_$a.obj; python3 $C/vtgate2.py $V/${x}_$a.obj > $V/${x}_$a.txt 2>&1; done; n=$((n+1))
VTB_HEAD_OBJ=$V/h_$a.obj python3 $C/vtbetter.py $a $V/h_$a.txt $V/n_$a.txt $G $V > $V/b_$a.txt 2>&1 || { echo "== $a"; grep -v NEW_OK $V/b_$a.txt | cut -c1-330; }; done; echo "PRE6 $n rows read"
