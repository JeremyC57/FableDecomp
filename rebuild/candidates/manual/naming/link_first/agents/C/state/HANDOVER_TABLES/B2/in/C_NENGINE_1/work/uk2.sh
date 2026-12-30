# uk2.sh OBJDIR OUT : usedcopies with the kit's names
S0=SCRATCH; X0=$S0/lanes/CB3/ne1; source $S0/lanes/CB3/ht.sh; cd $W; D=$X0/uk_2; mkdir -p $D; rm -f $D/*; cp $1/*.obj $D/; ls $D | sed 's/\..*//' > $X0/uk2.rows; W=$X0/t2 PYTHONPATH=$S0/lanes/CB1/t FABLE_EXE=$FABLE_EXE nice -n 19 python3 $S0/lanes/CB1/t/usedcopies.py --all $D $X0/uk2.rows > $2 2>&1; rm -rf $D
