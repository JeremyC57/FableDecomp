# dk.sh ROW [ADDR NAME]...: trial of nv/del1/d/ROW.cpp (headers from nv/ove): own function, named copies, used differing copies
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; cd $W; r=$1; shift; python3 $L/tools/try_ovl.py $L/nv/ove $L/nv/del1/d/$r.cpp $r
while [ $# -gt 0 ]; do python3 $L/tools/thinck.py $L/nv/ovlo/$r.obj $1 "$2" | cut -c1-210 | grep -v "CALL 00bfe9bc"; shift 2; done
mkdir -p $L/nv/uct/k; rm -f $L/nv/uct/k/*; cp $L/nv/ovlo/$r.obj $L/nv/uct/k/; echo $r > $L/nv/uct/r; W=$W PYTHONPATH=$S/lanes/CB1/t FABLE_EXE=$FABLE_EXE python3 $S/lanes/CB1/t/usedcopies.py $L/nv/uct/k $L/nv/uct/r | cut -c1-260
(cd $S/wt_cb3_t; W=$S/wt_cb3_t FABLE_ROOT=$S/wt_cb3_t python3 $LT/coordinator/vtgate2.py $L/nv/ovlo/$r.obj 2>&1 | grep " BAD \|vftable" | cut -c1-260)
