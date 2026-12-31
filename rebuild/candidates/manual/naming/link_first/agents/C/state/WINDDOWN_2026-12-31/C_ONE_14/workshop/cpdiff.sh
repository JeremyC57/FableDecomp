# cpdiff.sh ROW HOME GREP : a copy in the stage's object of ROW against the object of its home (own helper)
S=${SCRATCH:?}; L=$S/lanes/CB2; W=$S/wt_coord; export S W; cd $L/names14; . ./env1.sh; S=${SCRATCH:?}; L=$S/lanes/CB2; cd $L/names14
python3 -B t/od.py w/C_ONE_14 $2 x >/dev/null 2>&1; cp $S/tmp1/od13/h.obj t/home.obj; python3 -B t/od.py w/C_ONE_14 $1 x >/dev/null 2>&1
f(){ objdump -dr -Mintel --no-show-raw-insn $1 | awk -v k="$2" '/^[0-9a-f]+ </{p=index($0,k)>0;next} /^$/{p=0} p' | sed 's/^ *[0-9a-f]*:\s*//; s/<.*>//'; }
diff -U40 <(f t/home.obj "$3") <(f $S/tmp1/od13/n.obj "$3") | head -${4:-90}
