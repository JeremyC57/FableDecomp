# one6b.sh KIT: tests of the kit, clash.py and sd6b.py now
export S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; source $L/e.sh; cd $S/wt_coord; export FABLE_ROOT=$S/wt_coord FABLE_EXE S
nice -n 15 python3 $L/r/clash.py $1; nice -n 15 python3 $L/r/sd6b.py $1; bash $L/r/pretest.sh $1; tail -3 $L/r/$1.tests.out; echo ONE6BDONE
