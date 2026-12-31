source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; export BT=wt_coord BASEREF=a1bb2df79495c0ecc0e7ce4471fc14c6f6467998; source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; export S L W; D=$L/v12/one11; cd $D
echo "== hand"; nice -n 19 bash hand.sh $D/all.lst > handrun.out 2>&1; tail -2 handrun.out
echo "== usedcopies"; nice -n 19 python3 $D/t/usedcopies.py --all obj all.lst
echo "== homes"; nice -n 19 python3 $D/t/homes.py --kit one11 C_ONE_11
echo "== foreignsel"; nice -n 19 python3 $D/t/foreignsel.py src obj $(cat all.lst)
echo "== altname"; nice -n 19 python3 $D/t/altname.py one11
echo "== headlost"; nice -n 19 python3 $D/t/headlost.py one11
echo "== draftnames"; nice -n 19 bash $D/t/draftnames.sh one11
echo "== localkept"; nice -n 19 python3 $D/t/localkept.py C_ONE_11 one11
echo "== includers"; nice -n 19 python3 $S/research/includers.py $D/all.lst
echo "== exe"; nice -n 19 python3 $S/swarm/tool/exe.py C_ONE_11 $D/src $D/obj $D/all.lst
echo "== retail"; nice -n 19 bash $S/swarm/tool/retail.sh C_ONE_11 $D/src $D/obj $D/all.lst
echo CHKEND
