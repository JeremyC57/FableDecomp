# tr.sh KEEP TAG: one variant of 0x00CBFB7D in xt: compile error / equality / used differing copies
F=$(ls rebuild/src/compiled/*/*/*_00cbfb7d.cpp); python3 $L/t/cbf.py $1 $F; python3 $L/t/cce.py 00cbfb7d | grep -v C4231 | grep error | head -4 | cut -c1-260
echo "== $2 $(nice python3 $L/t/eqall2.py 00cbfb7d | tail -1 | cut -c1-200)"; nice python3 $L/t/usedcopies.py $L/v12/cx 00cbfb7d | cut -c1-200
