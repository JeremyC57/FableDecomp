# chk.sh DIR : own function of every row of DIR against Fable.exe incl. call targets, and the copies that differ from a home
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6
cat $1/log | cut -c1-400 | tail -12; python3 $K/L3/own.py "$@"; python3 $K/L1/landed.py $1 | grep -v GetStaticDefinition | cut -c1-230
