# ctl.sh : x24's error control (ctlx.py, ctls.py; only the paths differ) in ov/cx on tt/tests and obj/n -> out/ctl.log, out/ctls.log. End words CTLDONE, CTLSALLDONE
source SCRATCH/lanes/CD2/nm24/env.sh; cd $X/ov/cx; : > $X/out/ctl.log; O='00783380|00859a70|0085afd0|0085b0d0|008686e0|008687a0|00868a80|008f4b00'
grep -vE "$O" $I/rows.txt | sort > l; (grep -v ^00f3 l | xargs -n 60; grep ^00f3 l | xargs -n 2) > ctl.lst
while read l; do flock $S/lanes/trial4.lock nice -n 19 env NPL=12 python3 ctlx.py $l </dev/null >> $X/out/ctl.log 2>&1; done < ctl.lst; echo CTLDONE >> $X/out/ctl.log
flock $S/lanes/trial4.lock nice -n 19 python3 ctls.py </dev/null > $X/out/ctls.log 2>&1; echo CTLSALLDONE >> $X/out/ctls.log
