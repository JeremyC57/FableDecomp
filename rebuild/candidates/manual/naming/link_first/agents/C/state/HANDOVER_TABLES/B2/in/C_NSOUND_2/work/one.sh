# one.sh ROW: the row's source against Fable.exe (own function)
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2; flock -s $S/lanes/head4.lock nice -n 19 timeout 100 python3 all.py $1; bash two.sh $1 $L/n2/obj/n/$1.obj
