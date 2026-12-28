# Research of the wrong copies, shared by two machines (28 December 2026)

Wrong copy = a function that a row's source makes the compiler write into its object, that is used there, and that has other bytes than Fable.exe has at that function's address. Count over all 58,978 rows: 4,435 in 2,560 rows, 1,252 homes.

`root/tmp1/cp/BRIEF.md` (task and rules, the addendum counts), `COOKBOOK.md` (proved cures of the pilot), `ALL_WRONG_*.tsv` (the count), `out/` (pilot answers and drafts; `drafts/mended/` wins over `drafts/`; `drafts/inc_merged` = all changed headers).

**Machine 2:** `bash setup.sh SCRATCH TREE` lays everything down under `SCRATCH/cr`; it must end with two equal sums and SETUP_DONE. TREE must have the sources of FullDecomp 43422759f4 (landings of C_FILLINSERT_1 and C_EMPTYSCRIPT_1 in). Then, with `. SCRATCH/cr/tmp1/cps/env.sh; export S; cd $S/tmp1/cp`:
1. `MKB=Q nice -n 10 python3 mech.py $PWD/mech/order.txt $PWD/mech/a 4 >> mech/a.log 2>&1` in the background: scripted cures for the 860 rows of the big families (about 25 minutes; resumable).
2. As soon as 100 or more rows are finished: `MKB=Q python3 mkb.py` writes batches `in/Q01.tsv ..` of what the script did not cure (at the end `mkb.py all`). One research agent per batch, then one critical reader per batch: texts of both tasks in `workflow.js` (batch names as args). At most 8 agents and 4 compiles at once.
3. Results go back as files of the B2 folder: `out/Q*.jsonl`, `out/drafts/` (only new files), `out/drafts/inc_Q*/`, `mech/a/*.cpp`, `mech/a/result.jsonl`, `out/{CURES,HEADERS}.tsv`, pushed after every finished batch. No objects, no file over 400 kB.
Machine 1 has the other 1,006 rows (small families), the 53 hosts with thin rows, and the pair families (cookbook 15).
