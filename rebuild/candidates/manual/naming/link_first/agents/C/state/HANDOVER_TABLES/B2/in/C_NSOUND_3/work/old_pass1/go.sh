# go.sh [ROW..]: compile rows against t and compare with Fable.exe
S=SCRATCH;L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH;L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n3; python3 all.py "$@"; echo GODONE
