# r16a.sh: objects of the kit and of HEAD on the lane's present head, then the inputs; end word R16ADONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; . ./env.sh; H="flock -s $S/lanes/head4.lock"; K="flock $S/lanes/trial4.lock nice -n 19"; : > r16a.log
$H bash $L/tools/ovsrc.sh $L/nt2 >> r16a.log 2>&1; rm -f obj/n/*.obj obj/h/*.obj
$H $K python3 all.py > logs/all.log 2>&1; grep -c EQUAL logs/all.log >> r16a.log; grep -v EQUAL logs/all.log | cut -c1-300 >> r16a.log
$H $K bash hobj.sh > logs/hobj.log 2>&1; ls obj/h/*.obj | wc -l >> r16a.log
bash fill.sh > logs/fill.log 2>&1; cat logs/fill.log | cut -c1-250 >> r16a.log; echo R16ADONE >> r16a.log
