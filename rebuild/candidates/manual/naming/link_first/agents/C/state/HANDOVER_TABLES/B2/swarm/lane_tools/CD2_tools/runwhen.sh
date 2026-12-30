# runwhen.sh KIT LINE DIR ...: for each kit waits until the census of the newest head is full, then runkit.sh; a census stop is tried again
S=SCRATCH; L=$S/lanes/CD2
while [ -n "$3" ]; do
  while :; do bash $L/tools/runkit.sh $1 $2 $3; grep -q "STOP census $1" $3/line.log || break
    while ! bash $S/research/censuscheck.sh $S/wt_cd2 > /dev/null 2>&1; do sleep 45; done; done
  shift 3; done
