# vtkit.sh KIT RUNDIR : gate step 6 before the gate: vtgate2 on every row object of the kit that emits a table, with the kit's own names; verdicts in RUNDIR/vtk/
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$KITS/$1; R=$2; mkdir -p $R/vtk; export VTG_EXTRA=$K/SELF_SYMBOLS.tsv
n=0; for a in $(cut -c1-8 $K/SELF_SYMBOLS.tsv | grep -E '^[0-9a-f]{8}'); do o=$R/$a.new.obj; [ -f "$o" ] || { echo "no object $a"; continue; }
 [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1)); python3 $LT/coordinator/vtgate2.py $o > $R/vtk/vt_$a.txt 2>&1
 v=$(tail -1 $R/vtk/vt_$a.txt); [ "$v" = "GATE2 OK" ] || { echo "$a $v"; grep -vE '^\s*[0-9]+ OK |^VTG_EXTRA' $R/vtk/vt_$a.txt | cut -c1-300; }; done; echo "checked $n"
# rows with a VT_ACCEPT line: the gate (step 6) wants the verdict word for word in the kit, logs/vt_<addr>.expected (object name as nortti.sh writes it)
[ -f $K/VT_ACCEPT.tsv ] && for a in $(cut -f1 $K/VT_ACCEPT.tsv | grep -E '^[0-9a-f]{8}$'); do f=$R/vtk/vt_$a.txt; [ -s $f ] || { echo "VT_ACCEPT $a: no table in its object"; continue; }
 for d in $K $L/extra/$1; do mkdir -p $d/logs; grep -v '^VTG_EXTRA' $f | sed "s/^$a\.new\.obj/$a.obj/" > $d/logs/vt_$a.expected; done; done
