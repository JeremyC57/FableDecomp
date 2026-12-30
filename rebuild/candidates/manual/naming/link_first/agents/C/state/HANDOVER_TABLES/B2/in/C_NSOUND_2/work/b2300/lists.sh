# lists.sh: checks on the lists and objects of the lane that compile nothing
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh>/dev/null; S=SCRATCH; L=$S/lanes/CD2; export S L FABLE_EXE; cd $L/n2; K=C_NSOUND_2
echo "== homechk"; bash $L/tools/homechk.sh $K n2 $L/in/$K $L/n2/obj/n 2>&1 | tail -12 | cut -c1-250
echo "== units"; python3 $L/tools/units.py n2 | tail -1; echo "== homes"; bash $L/tools/homes/run.sh n2 $K 2>&1 | grep -v "^known" | cut -c1-200
echo "== localmodel"; (cd $L; python3 tools/localmodel.py $L/tree n2/src/*.cpp | tail -30 | cut -c1-200)
echo "== unwpar"; bash $L/tools/unwpar.sh $K; echo "== unwck"; python3 $L/tools/unwck.py $K; echo "== goneuse"; python3 $L/tools/goneuse.py $K | cut -c1-200; echo "== callers"; python3 $L/tools/callers3.py $K | grep -v "^TABLE" | cut -c1-250; echo LISTSDONE
