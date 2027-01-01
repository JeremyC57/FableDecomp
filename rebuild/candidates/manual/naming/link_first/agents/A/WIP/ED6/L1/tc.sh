# tc.sh DIR : compile DIR/rows from DIR (snapshot + DIR/rebuild) into DIR/on and say for each row whether its own function is equal
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; D=$1; export NAMES1_FLAGS=${NAMES1_FLAGS:-$S/lanes/ED2/snapflags.tsv}   # flags of the head (pairs.pkl is of 31 Dec)
(export ED6W=$S/lanes/ED2/snap W=$S/lanes/ED2/snap; . ./env1.sh; export W=$S/lanes/ED2/snap/; nice -n 10 python3 -B sample.py $D/rows $D $D/on > $D/log 2>&1; tail -2 $D/log | cut -c1-200)
for a in $(cat $D/rows); do [ -f $D/on/obj/$a.obj ] || echo "no object $a"; done
