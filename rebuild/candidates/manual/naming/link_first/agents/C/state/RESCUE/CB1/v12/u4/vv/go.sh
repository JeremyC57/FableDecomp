source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; U=$L/v12/u4; cd $W
for f in "$@"; do a=${f%%.*}; mkdir -p $U/vv/$f; cp $U/vv/$f.cpp $U/src/$a.cpp; flock $S/lanes/trial.lock bash $U/comp.sh $a; cp $U/obj/$a.obj $U/vv/$f/$a.obj; cp $U/bak6/$a.cpp $U/src/$a.cpp
timeout 60 python3 $U/own.py $a | cut -c1-200; PYTHONPATH=$L/t python3 $L/t/usedcopies.py $U/vv/$f $a | grep "USED by" | cut -f2 | sort | tr '\n' ' '; echo "<- $f"; done; echo GODONE
