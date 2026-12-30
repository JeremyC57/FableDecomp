S=SCRATCH; L=$S/lanes/CD2; cd $L/n2; source $L/ht.sh >/dev/null 2>&1; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2
env NPL=60 python3 ptm/objmutp.py 00c355e0 00c25b10 00c11d00 00c48640 00c354a0 00c48290 00c25c20 00c35510; echo PMUTDONE
