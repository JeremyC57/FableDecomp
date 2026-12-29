# C_WSCRIPT_1 (lane 4): PREPARED, only the build is left (build waits for the order of main; no other kit has to land first)
L=$S/lanes/CD2, folder $L/ws1, input $L/in/C_WSCRIPT_1 (fill.sh writes it), README draft $L/readme_wscript1.md. Trials stand on head 4c8d6bf9419e4d7250b7866455a03f9bd7a739ad.
- 93 rows (004940ac goes with C_NTEXT_8). No shared header, no flag, no name, no table line changes. HOME_CHANGE, CATALOG_EDITS, DESCRIPTIVE, HAND are empty.
- Texts: remake.sh = st.orig (prepared texts) + edit1.py + edit2.py + new/ (25 whole texts, guarded by new.md5: it stops when HEAD's text of such a row changes). Do not edit src/ by hand.
- Tests: gent.py + gent2.py + gens.py -> tests/ (82; 81 new, 00864ff0 = landed one with two more checks); MODEL_TESTS.tsv = the 11 rows that keep a landed test (rule "copies only", co.tsv).
- Results (all2.log, all3.log, ctl3.log, c4.log, c5.log): own bytes 93 EQUAL against Fable.exe (retail.tsv), used copies that differ 130 -> 0, unused 83 -> 2 (0054e980 / 00485468, 005c47d5 / 004118c0, both as at HEAD), new 0; 6b PASS, 0 clashes, 10 debts of HEAD; tests 82 PASS with the row's object, none links alone; landed tests 93 PASS; error control 525 / 510, explained in miss.txt; class tables PASS (23 rows); gained 0; one access letter wrong as at HEAD (00541120).
- Loop form: no row is a script Main or has an endless loop, inline_depth 0. No landed row steered only for a destructor call was met.
- Open question to main: alt/00541120.cpp and alt/00794d90.cpp are the same functions on shared headers (own bytes equal), each with ONE new unused copy that differs (00485468; 00793a00). Not in the kit. To take one: copy it to new/, add HEAD's md5 to new.md5, run all3.sh.
## Next (FINISH)
1. Ticket lane4. If HEAD4 is another head: `bash all2.sh` (end word ALL2DONE; it needs about 40 minutes), numbers in the README are checked by rdm.py.
2. `nohup bash build1.sh` (BUILD1DONE), then `python3 expect.py` (no address should move: good is `equal, written 0`), `bash pre2.sh` (PRE2DONE; calls fin.sh, that calls rdm.py: README, MODEL_TESTS.tsv, logs CONTROL/retail/co).
3. `bash $S/swarm/tool/exekit.sh C_WSCRIPT_1 FOLDER_OF_BUILT_OBJECTS`, output into the kit's logs as exe.txt. README tokens BASESHA GATEDSHA PREBASE STEPS STEP6 TESTLINE NONAMELINE NEQOLD are filled then.
