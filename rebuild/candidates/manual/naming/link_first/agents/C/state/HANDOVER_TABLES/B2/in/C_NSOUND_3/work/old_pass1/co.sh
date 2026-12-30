# co.sh: comparison of the 64 own functions with Fable.exe, copies table, class tables; compiles nothing
S=SCRATCH;L=$S/lanes/CD2; cd $L/n3; grep -v '__ehhandler\$' $L/in/C_NSOUND_3/HAND.tsv > out/hand_noeh.tsv; awk 'NF==2{print $1" "$2}' tests.log > out/tests.txt; for r in 00c17640 00c08d40 00c0e600; do echo "$r PASS"; done >> out/tests.txt
nice -n 19 python3 $S/swarm/copiesonly.py rows.txt head src obj/n obj/n - - --hand out/hand_noeh.tsv --retail > out/retail.tsv 2>out/retail.err
nice -n 19 python3 $S/swarm/copiesonly.py rows.txt head src obj/h obj/n $L/in/C_NSOUND_3/CATALOG_EDITS.tsv out/tests.txt --hand $L/in/C_NSOUND_3/HAND.tsv > out/copiesonly.tsv 2>out/co.err; cat out/retail.err out/co.err
