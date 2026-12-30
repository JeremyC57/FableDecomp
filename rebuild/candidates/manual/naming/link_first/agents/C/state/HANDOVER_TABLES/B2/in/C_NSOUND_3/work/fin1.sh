# fin1.sh: what compiles nothing, on the present objects: tables, joined rows, copies, lists, Fable.exe, class tables; the word FIN1DONE at the end
S=SCRATCH;L=$S/lanes/CD2; cd $L/n3; H="flock -s $S/lanes/head4.lock nice -n 19"
$H bash fill.sh > fill.log 2>&1; $H bash chkall.sh > chkall.log 2>&1; ($H bash lists.sh) > lists.log 2>&1; $H bash co.sh > co.log 2>&1; $H bash join.sh > join.log 2>&1; $H bash exe286.sh > exe286.log 2>&1
$H bash $L/tools/vt6.sh C_NSOUND_3 n3 > vt6.log 2>&1; $H python3 oldw.py > oldw.log 2>&1; echo FIN1DONE > fin1.log
