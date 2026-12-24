# trial.sh BKIT PATCH: reset xt, apply B's patch, equality + differing copies + tests
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $L/xt; export PYTHONPATH=$L/t W=$L/xt FABLE_ROOT=$L/xt FABLE_REPO=$L/xt
K=$1; O=$L/v12/trial_$K; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git apply --reject $L/bh/$K/$2 > $O.apply 2>&1; [ -s $L/bh/$K/flags.tsv ] && cat $L/bh/$K/flags.tsv > $O.flags; grep -v "^\(005b43a2\|005ba7f9\)$" $L/v12/$K.lst > $O.lst
[ -f $L/v12/$K.fl ] && python3 $L/t/setflags.py $L/v12/$K.fl
nice -n 12 python3 $L/t/eqall2.py $(cat $O.lst) > $O.eq 2>&1; nice -n 12 python3 $L/t/neqx.py $L/v12/cx $(cat $O.lst) > $O.neq 2>&1; nice -n 12 bash $L/t/xttest.sh $K $(cat $O.lst) > $O.tests 2>&1; echo DONE $K > $O.done
