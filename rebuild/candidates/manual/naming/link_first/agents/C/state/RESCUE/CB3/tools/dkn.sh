# dkn.sh TREE DIR ROW [ADDR NAME]...: as dk.sh for DIR/ROW.cpp with the headers of TREE
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; cd $W; T=$1; P=$2; r=$3; shift 3; python3 $L/tools/try_ovl.py $T $P/$r.cpp $r
while [ $# -gt 0 ]; do python3 $L/tools/thinck.py $L/nv/ovlo/$r.obj $1 "$2" | cut -c1-210 | grep -v "CALL 00bfe9bc"; shift 2; done
mkdir -p $L/nv/uct/k; rm -f $L/nv/uct/k/*; cp $L/nv/ovlo/$r.obj $L/nv/uct/k/; echo $r > $L/nv/uct/r; W=$W PYTHONPATH=$S/lanes/CB1/t FABLE_EXE=$FABLE_EXE python3 $S/lanes/CB1/t/usedcopies.py $L/nv/uct/k $L/nv/uct/r | cut -c1-260
(cd $S/wt_cb3_t; W=$S/wt_cb3_t FABLE_ROOT=$S/wt_cb3_t python3 $LT/coordinator/vtgate2.py $L/nv/ovlo/$r.obj 2>&1 | grep " BAD \|vftable" | cut -c1-260)
