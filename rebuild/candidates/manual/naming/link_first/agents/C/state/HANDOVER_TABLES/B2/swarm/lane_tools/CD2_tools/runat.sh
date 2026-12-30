# runat.sh KIT LINE.sh DIR COMMIT: runkit.sh at a given commit (its census must be full)
S=SCRATCH; L=$S/lanes/CD2; K=$1; B=$(git -C $S/wt_cd2 rev-parse $4) || exit 1; echo $B > $3/base.txt
bash $L/tools/thinof.sh $B $L/in/$K/rows.txt; BASEREF=$B bash $2 > $3/line.log 2>&1; echo ENDED >> $3/line.log; date -u; cut -c1-400 $3/line.log; tail -4 $L/$K.build.log | cut -c1-300; grep -v "^$" $L/$K.pb.log | tail -16 | cut -c1-260
