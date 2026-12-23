How to use the RS4 scripts for any address range (for account C)
Set S to the scratchpad that holds lanes/LK2/lp4 (objects), wine, dl/game and research/RS4. Source tree: SRCROOT, default work/snap (state 83b8c40e2a = state of the objects).
1. python3 tools/lists.py 00980000 00bfffff my.tsv      which edit each row of the range could take (lists/C_*.tsv are these two lists, made already, NOT compiled)
2. nice -n 10 python3 tools/batch.py my.tsv my_proven.tsv   makes the edits, compiles, compares; PASS rows: finished source in proven/<row>.cpp. Can be stopped and started again.
3. python3 tools/prove_header.py <header> <folder with the changed header> out.tsv   the same for a header: every row that includes it
4. grep a function or row in COPIES_CAUSES.tsv: cause, behaviour, first difference per copy
5. python3 tools/emu.py --only <part of the name>      does a differing copy behave like retail?  tools/hand20.py [seed]: 20 random copies side by side
Order in which the lists are made from new objects: copies2.py, classify.py, reached.py, pp.py, srcdef.py, emu.py, cause.py, report.py, spell.py, finish.py (work/*.pkl).
