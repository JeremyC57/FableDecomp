#!/bin/bash
# waits for gen14 (PID $1), then the new inputs and a second round on them
cd "$(dirname "$(readlink -f "$0")")"
E0=$(date +%s);while kill -0 $1 2>/dev/null && [ $(( $(date +%s)-E0 )) -lt 150 ];do sleep 2;done
kill $1 2>/dev/null
st(){ echo "== $1 $(date +%H:%M:%S)"; nice timeout ${2:-300} python3 $1.py > log/g_$1.txt 2>&1 || echo "FAILED $1"; tail -2 log/g_$1.txt; }
st mkauto 600; python3 t_conf.py || exit 1
echo "== run_all $(date +%H:%M:%S)"; nice ./run_all.sh > log/run2.txt 2>&1; echo RC $?
st gen15 1200; st gen14 200; st gen7 300; st gen3 300; st gent 400; st mkauto 600
echo "== run_all $(date +%H:%M:%S)"; nice ./run_all.sh > log/run3.txt 2>&1; echo RC $?
echo ALL9 DONE $(date +%H:%M:%S)
