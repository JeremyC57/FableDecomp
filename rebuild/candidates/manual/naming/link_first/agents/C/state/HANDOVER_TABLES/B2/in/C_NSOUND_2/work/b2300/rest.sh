S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; Q="flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19"; : > k1.log
split -l 14 rows.txt rk_; for f in rk_*; do NPL=6 $Q python3 objmut.py $(cat $f) >> k1.log 2>&1; rm $f; done; echo K1DONE >> k1.log
$Q bash noobj.sh > noobj.log 2>&1
$Q bash -c "source $L/ht.sh; cd $S/lanes/CD2/n2; python3 unwt.py" > unwt.log 2>&1
$Q bash chkall.sh > chkall.log 2>&1
bash post.sh > post.log 2>&1; echo RESTDONE
