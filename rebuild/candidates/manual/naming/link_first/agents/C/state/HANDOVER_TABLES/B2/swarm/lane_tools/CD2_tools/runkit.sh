# runkit.sh KIT LINE.sh DIR: thin-row check and the build line of a kit at the newest FullDecomp-C; writes DIR/base.txt and DIR/line.log
S=SCRATCH; L=$S/lanes/CD2; K=$1; case $K in C_FILEFONT_1|C_CWADFILE_1) while pgrep -f "line[^ ]*sh C_SCRIPTHANDLE_1" > /dev/null; do sleep 15; done;; esac   # C: D1's C_SCRIPTHANDLE_1 goes first when it waits or builds
exec 7>$S/lanes/build.lock; flock 7; git -C $S/wt_cd2 fetch -q origin FullDecomp-C; B=$(git -C $S/wt_cd2 rev-parse origin/FullDecomp-C); echo $B > $3/base.txt; exec 7>&-
bash $L/tools/thinof.sh $B $L/in/$K/rows.txt; python3 $L/tools/prune.py $K $B; BASEREF=$B bash $2 > $3/line.log 2>&1; echo ENDED >> $3/line.log; date -u; cut -c1-400 $3/line.log; tail -4 $L/$K.build.log | cut -c1-300; grep -v "^$" $L/$K.pb.log | tail -16 | cut -c1-260
