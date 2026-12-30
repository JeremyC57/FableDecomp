# partb.sh: remake on the lane's head, the texts against those of part A, every check, then the build. End word PARTBDONE in partb.log
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; exec > partb.log 2>&1 </dev/null
bash remake.sh | tail -6; for d in src tests tests_only hdr; do diff -r $d b2300/${d}_new && echo "$d as in part A"; done
bash r12.sh; bash r13.sh; echo CHECKSDONE
