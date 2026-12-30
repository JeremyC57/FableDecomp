source SCRATCH/lanes/CD2/ht.sh; export S=SCRATCH; export L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/x24
flock -s $S/lanes/head4.lock nice -n 19 python3 trim.py "$@"
