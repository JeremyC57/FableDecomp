cd $(dirname $0); source ./e4.sh; bash steps.sh; tail -9 w/steps.log
(export EQTMP=$S/swarm/tmp; env -u PYTHONPATH bash lk1.sh python3 $S/swarm/eqdry.py $PWD/in/$K $PWD/w/$K/headobj/obj $PWD/w/$K/one/obj > chk/eqdry2.txt 2>&1); tail -2 chk/eqdry2.txt
env -u PYTHONPATH python3 usednow.py w/$K w/$K/rows 2>&1 | tail -2
bash $S/swarm/localm.sh $K $PWD/in/$K | tail -1; diff -rq in/$K $S/swarm/tmp/in04.before; echo AGAIN7DONE
