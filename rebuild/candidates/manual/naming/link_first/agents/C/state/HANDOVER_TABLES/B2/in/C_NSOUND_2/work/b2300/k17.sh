# k17.sh: the builder's proof of the unwind rows again (ehtry2.py wrote the three HOME_CHANGE.tsv lines twice). End word K17DONE
S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; until grep -q '^== lists' r16.log; do sleep 10; done
flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 bash -c "source $L/ht.sh >/dev/null 2>&1; S=$S; L=$L; export S L FABLE_EXE; cd $L/n2; python3 ehtry2.py" > ehtry.log 2>&1; echo K17DONE >> ehtry.log
