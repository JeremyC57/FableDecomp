# lists.sh kNN OBJ_BASE [HAND] : every pre-build list on OBJ_BASE/{n,h} (tools/nh.sh): outdiff, selpick, strongpre, kitlists, relname, alignpre, call targets (4c), row data (4d) -> kNN/lists.out, kNN/OUTDIFF.txt
cd LANEROOT/p9_b6; source env3; W=LANEROOT/p9_b6/wt3; K=$1; L=$2; H=${3:-$K/HAND.tsv}; mkdir -p $L/ob; exec > $K/lists.out 2>&1
for d in n h; do for f in $L/$d/*.obj; do cp $f $L/ob/$(basename $f .obj).$d.obj; done; done; ls $K/thin | cut -c1-8 > $L/rows.txt
nice -n 15 python3 ../sr/outdiff.py $W $L/n $L/h $L/od $H | tee $K/OUTDIFF.txt; echo; nice -n 15 python3 ../sr/selpick.py $W $L/n $L/h $L/od; echo "selpick rc=$?"
nice -n 15 python3 ../sr/strongpre.py $W $L/n $L/h $L/wk $H; echo "strongpre rc=$?"; python3 ../sr/kitlists.py $W $K/HAND.tsv $K/KIT.tsv; echo "kitlists rc=$?"
RELNAME_TREE=$W python3 tools/relname.py $K $L/ob | grep " DIFF\|{"; python3 tools/alignpre.py $K $L/ob; bash tools/ctobj.sh $PWD/$K $PWD/$L/n 30 $PWD/$H; bash tools/rdpre.sh $PWD/$L $PWD/$L/n; echo LISTS_DONE
