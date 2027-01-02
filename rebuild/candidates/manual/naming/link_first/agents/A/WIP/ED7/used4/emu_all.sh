cd $L/kit_C_USED_4; export PYTHONPATH=$S/oc/pyemu:$KEEP; mkdir -p emu
for a in 006773f0 006bc290 0074c5f0 0077ce00 007b1f10 007b5740 007b7d20 007d0070 007d0a40 007e81b0; do nice -n 10 python3 emu_transfer.py "$FABLE_EXE" o/$a.obj $a > emu/$a.txt 2>&1; done; echo EMU ALL DONE >> emu/done
