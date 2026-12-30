S=SCRATCH;L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH;L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2
bash $L/tools/ovsrc.sh $L/n2; echo == compile; python3 all.py $R; [ -n "$ONLYC" ] || { echo == tests; bash run7.sh ${R:-$(cat rows.txt)} | cut -c1-300; }; echo RUN2DONE
