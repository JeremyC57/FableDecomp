S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4
for a in $(cat $L/in/O_OPV/rows.txt); do echo "== $a"; timeout 200 bash $L/r/qk.sh O_OPV $a | cut -c1-500; grep NEQ $L/qk/O_OPV/c/$a.out | cut -c1-200; python3 $L/r/fnsz.py '??1?$vector@W4EOp' $L/qk/O_OPV/c/$a.n.obj | cut -c1-200; done; echo OPVDONE
