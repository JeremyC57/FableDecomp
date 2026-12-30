# rest.sh: after remake.sh: objects, tests, lists (full.sh), then the tries with the shared headers, tests without object, error controls, the rows on the newest head
S=SCRATCH; L=$S/lanes/CD2; cd $L/n3; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"
bash full.sh; $Q bash -c "bash hc/go.sh > hc/go.log 2>&1; cd $L/n3; bash noobj.sh > noobj.log 2>&1"; bash k1.sh
$Q bash $L/d4/headtry.sh n3 FullDecomp-B > headtry.log 2>&1; echo RESTDONE >> headtry.log
