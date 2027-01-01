# put.sh DIR ROW.. : copy the snapshot's texts of the rows into DIR/rebuild and write DIR/rows
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; D=$1; shift; mkdir -p $D
for a in "$@"; do (cd $S/lanes/ED2/snap && cp --parents rebuild/src/compiled/*/*/*_$a.cpp $N/$D/); done; echo "$@" | tr ' ' '\n' > $D/rows
