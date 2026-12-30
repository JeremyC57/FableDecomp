S=SCRATCH; export S L=$S/lanes/CD2; cd $L
flock -s $S/lanes/head4.lock flock $S/lanes/trial4.lock nice -n 19 timeout 560 python3 x24/trymy24.py C_NMIX_24 $L/x24/st --thin --keep "$@" </dev/null 2>&1 | sed 's/(edits left: [0-9]*)//' | cut -c1-430
