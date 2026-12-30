# steps.sh : after a text change (bash n.sh first): grades, objects, tests, tables, copies, input (redo.sh), Fable.exe, 7c/7d dry, local models, kept classes. End word STEPSDONE in w/steps.log
source ./e8.sh; export PYTHONPATH=$PWD FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" EQTMP=$S/swarm/tmp; T=w/$K
{ bash all.sh; python3 -B fixtests.py; bash redo.sh
grep -v -x -F -f <(ls $T/head/obj | cut -c1-8) $T/rows > w/hrows; [ -s w/hrows ] && python3 -B sample.py w/hrows $W $T/head
python3 $S/swarm/eqdry.py $PWD/in/$K $PWD/$T/head/obj $PWD/$T/one/obj > chk/eqdry.txt 2>&1; tail -1 chk/eqdry.txt; grep ^STOP chk/eqdry.txt | cut -c1-200
if grep -q "^STOP RENAME" chk/eqdry.txt; then grep "^STOP RENAME" chk/eqdry.txt | awk '{print $3}' >> $T/leafonly; sort -u -o $T/leafonly $T/leafonly; bash redo.sh; python3 $S/swarm/eqdry.py $PWD/in/$K $PWD/$T/head/obj $PWD/$T/one/obj > chk/eqdry.txt 2>&1; tail -1 chk/eqdry.txt; fi
python3 anon.py $T/one/obj $T/one/NAMES.tsv chk/NAMES.anon.tsv | cut -c1-100
python3 -B ../tool/exe.py $K $T/one/src $T/one/obj $T/rows chk/NAMES.anon.tsv chk/NAMES.anon.tsv.sym > chk/exe2.txt 2>&1; tail -1 chk/exe2.txt
bash ../tool/retail.sh $K $T/one/src $T/one/obj $T/rows chk/NAMES.anon.tsv chk/NAMES.anon.tsv.sym > chk/retail.txt 2>&1; tail -1 chk/retail.txt
bash lm.sh; bash $S/swarm/localm.sh $K $PWD/in/$K | tail -1; python3 -B lkept.py $K | grep -v "^   "; python3 -B hdrclass.py $T > chk/hdrclass.txt; python3 -B may.py $K $T/rows $T/one/src $T/head/obj $T/one/obj in/$K $PWD/chk/may.txt | tail -2; tail -2 chk/may.txt
echo STEPSDONE; } > w/steps.log 2>&1
