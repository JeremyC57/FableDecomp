# as5.sh NAME ROW...: autoshare.py in lots of 4 under the trial lock; log tt/NAME.log
export S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; source $L/e.sh; cd $S/wt_coord; export FABLE_EXE L S; N=$1; shift; : > $L/tt/$N.log
while [ $# -gt 0 ]; do R="${@:1:4}"; shift 4 2>/dev/null || shift $#; flock $S/lanes/trial.lock nice -n 19 python3 $L/r/autoshare.py $L/tt/as $R >> $L/tt/$N.log 2>&1; done; echo AS5DONE >> $L/tt/$N.log
