# uck.sh : used and unused copies that differ from their homes, HEAD's and the kit's objects -> uk_h.txt uk_n.txt
S0=SCRATCH; X0=$S0/lanes/CB3/ne1; source $S0/lanes/CB3/ht.sh; cd $W
for x in n h; do D=$X0/uk_$x; mkdir -p $D; rm -f $D/*; cp $X0/obj/$x/*.obj $D/; ls $D | sed 's/\..*//' > $X0/uk.rows; W=$W PYTHONPATH=$S0/lanes/CB1/t FABLE_EXE=$FABLE_EXE nice -n 19 python3 $S0/lanes/CB1/t/usedcopies.py --all $D $X0/uk.rows > $X0/uk_$x.txt 2>&1; done
