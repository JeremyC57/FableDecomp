. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; . $S/keep/ED6/J/env.sh; cd $N; export N W KEEP
for a in "$@"; do t=$(ls $W/rebuild/tests/*/*/*_${a}_test.cpp); d=w/SL1/st/${t#$W/}; mkdir -p $(dirname $d); cp w/SL1/ts/$a.cpp $d; cp w/SL1/o/$a.obj w/SL1/st/on/; done
bash w/T14/t.sh w/SL1/st "$@"
