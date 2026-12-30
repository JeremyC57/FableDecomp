# join.sh: the rows that join unedited: own functions against Fable.exe (names of C_NSOUND_2 added), and the four unwind rows with the other head comment
S=SCRATCH;L=$S/lanes/CD2; cd $L/n3; (cat $L/in/C_NSOUND_3/HAND.tsv; tail -n +2 $L/in/C_NSOUND_2/HAND.tsv) > out/hand_both.tsv
python3 $S/swarm/copiesonly.py joined.txt head out/jsrc joinobj joinobj - - --hand out/hand_both.tsv --retail > out/retail_joined.tsv 2>out/rj.err; cat out/rj.err; grep -v "	EQUAL" out/retail_joined.tsv | cut -c1-200; (source $L/ht.sh >/dev/null; export FABLE_EXE; python3 SCRATCH/lanes/CD2/n3/chk4.py) | cut -c1-60
