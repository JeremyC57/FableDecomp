# uk1.sh ROW.. : differing copies in the kit's object of these rows
S0=SCRATCH; X0=$S0/lanes/CB3/ne1; source $S0/lanes/CB3/ht.sh; cd $W; D=$X0/uk_1; mkdir -p $D; rm -f $D/*; for r in "$@"; do cp $X0/obj/n/$r.obj $D/; done
W=$W PYTHONPATH=$S0/lanes/CB1/t FABLE_EXE=$FABLE_EXE python3 $S0/lanes/CB1/t/usedcopies.py --all $D "$@" 2>&1 | grep -vP "Unwind|\t(0065d5a0|0065d507|0065d533|0065da6b)\t5\tbytes\tunused" | cut -c1-260
