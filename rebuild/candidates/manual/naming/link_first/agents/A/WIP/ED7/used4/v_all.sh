cd $L/kit_C_USED_4; export PYTHONPATH=$KEEP:$S/oc/pyemu:$PWD
for a in 007e81b0 007b5740 006bc290 007b7d20 007d0070 006773f0 0074c5f0 00676ad0; do python3 varm.py $a 1; done > v_all.log 2>&1
python3 varm.py 0077ce00 2 >> v_all.log 2>&1; python3 varm.py 007b1f10 4 >> v_all.log 2>&1; python3 varm.py 007d0a40 4 >> v_all.log 2>&1; echo V ALL DONE >> v_all.log
