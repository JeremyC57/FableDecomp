# s6s.sh KIT: gate step 6 on a built kit's objects, from wt_cb4_t (tree files are only read; a build may hold it)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/t.sh; cd $W; bash $RS/RS1/tools/step6.sh $L/b/$1 check > $L/$1.step6.txt 2>&1; cut -d' ' -f2 $L/$1.step6.txt | sort | uniq -c
