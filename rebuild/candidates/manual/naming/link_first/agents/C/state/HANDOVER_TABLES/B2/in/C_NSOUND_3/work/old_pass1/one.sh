# one.sh ROW NAME FILE [flags]: one trial compile of FILE against t, own function against Fable.exe
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n3; r=$1; n=$2; f=$3; shift 3
bash cc.sh $f obj/try_$r.obj "$@"; python3 $L/x5/fn.py obj/try_$r.obj $r "$n" | cut -c1-600 | head -30
