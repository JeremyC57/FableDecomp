# trial2.sh : new and HEAD objects of every row in the small tree $L/w2
E=$KEEP/VARS_2; O=$L/hobj_E4_VARS_2; mkdir -p $O; R=$(cat $E/rows.txt); cd $L/w2; bash $E/apply.sh; for a in $R; do bash $L/tools/try2.sh $a; cp $L/try/$a.obj $O/$a.new.obj; done > $L/try_E4_VARS_2.log 2>&1
bash $L/tools/w2get.sh $R; for a in $R; do bash $L/tools/try2.sh $a >/dev/null 2>&1; cp $L/try/$a.obj $O/$a.head.obj; done; bash $E/apply.sh > /dev/null; echo "## END"
