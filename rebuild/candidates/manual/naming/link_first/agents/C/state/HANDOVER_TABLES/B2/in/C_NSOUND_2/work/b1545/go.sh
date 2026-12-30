S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh >/dev/null 2>&1; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2
python3 b1545/unwt6.py
for r in 00c16900 01211d52; do timeout 100 bash cch.sh $L/n2/b1545/w/$r.cpp $L/n2/b1545/w/$r.x.obj /O2 /Oy /W3 /EHsc; timeout 100 bash cc.sh $L/n2/b1545/w/$r.cpp $L/n2/b1545/w/$r.t.obj /O2 /Oy /W3 /EHsc; python3 cmpo.py $L/n2/b1545/w/$r.x.obj $L/n2/b1545/w/$r.t.obj && echo $r same; done; python3 $L/x5/fn.py $L/n2/b1545/w/00c16900.t.obj 00c16900 '??0PKCWideString@@QAE@ABV0@@Z'
