# after_finish.sh KIT: control logs: the two library functions against Fable.exe, and the order of CodaContext.obj's functions
C=$KITS/${N:-$1}/logs/control; mkdir -p $C; cp $L/v12/cd/libbytes.py $L/v12/cd/order.py $C/; B=$S/sdk/gamecoda/tree/CODA/lib/Win32/CODAApi.lib; python3 $C/libbytes.py $B "$FABLE_EXE" > $C/libbytes.txt 2>&1; python3 $C/order.py $B $S/wt_coord > $C/order.txt 2>&1
