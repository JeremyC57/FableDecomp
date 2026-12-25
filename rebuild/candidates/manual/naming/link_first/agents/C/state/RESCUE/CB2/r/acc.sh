# acc.sh KIT : main's access.py on the trial objects; a thin row of a row of the kit is left out (its trial object read HEAD's parent; the parent's object holds the function)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; export S; D=$R/acc; mkdir -p $D; find $D -maxdepth 1 -type l -delete; . $L/e.sh
for a in $(cat $R/in.txt); do p=$(python3 $L/r/thinp.py $K $a); [ -n "$p" ] && [ -f $R/e/$p.obj ] && continue; [ -f $R/e/$a.obj ] && ln -s $R/e/$a.obj $D/$a.obj; done
cd $S/wt_cb2_g; python3 $S/research/access.py $K $D 2>&1
