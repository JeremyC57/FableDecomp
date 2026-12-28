# C_NTEXT_8 (lane 4, folder lanes/CD2/t8) - prepared, not built; 7 header diffs in swarm/hdr/C_NTEXT_8 wait for main's yes
- 114 rows = 107 of the order + 0056e5ca 005c14c4 00661287 0066124b 006611f7 004c46c0 00496fd0 (the last one also in C_NTEXT_1). The build adds the unedited thin rows 0043e420 and 0051d1e0.
- Texts: `python3 t8/edit.py` makes t8/st new from st.orig with edit1..edit9.py; `hdr.py TREE OUT` writes the seven header texts on any head (run it on the head the lane stands on when it moves). `remake.sh` = edit + src + objects, `fill.sh` = lists in in/C_NTEXT_8.
- Local classes: hdrtry.log (one try with each shared header), adopt.json (20 replaced), loc.py -> loc.md.txt = LOCALTABLE of the README.
- Tests: gent.py + gent2.py + gens.py write 81 own-object tests; `rt.sh ROW..` runs them, `ctl.sh` the error controls (ctl.log). 33 model tests in MODEL_TESTS.tsv (logs rt7.log).
- All checks in one go: `bash t8/q4.sh` (q4.log, end word Q4DONE). 6b runs in the frozen tree through chkt.sh, sd6b_t.py, clash_t.py (same tools, other tree), because wt_cd2 was building.
- README text: readme_ntext8.md (tokens in capitals are filled at the end: BASESHA GATEDSHA PREBASE STEPS TESTLINE ERRLINE STEP6 READERLINE UNUSEDLINE MISSLIST LOCALTABLE NONAMELINE NEQOLD HDRNEW).
- Left for the build: build1.sh (put the base sha of lanes/HEAD4 into build1.sh and commit.txt), expect.py, fin.sh (needs rdm.py after the model of n1/rdm.py: copies MODEL_TESTS.tsv into the kit).
