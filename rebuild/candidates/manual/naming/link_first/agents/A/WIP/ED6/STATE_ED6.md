# 11:20 UTC, 2 Jan
- Landed: C_SLOT_1 (84f1f596a8), C_STATIC_1 (e7627f0cef), C_SLOT_2 (377b17ede3). Handed to main 11:15: C_SLOT_3 (hash 5920985394afc75ed9b27d6f36d805183698a4a8, built on c554d04ba8).
- C_SLOT_4: building on 50e232b87a with --harmless (w/T7/run60.time, run60.log). After RUN END: w/SL1/stage.sh C_SLOT_4 4 table; vals_C_SLOT_4.json (MUT TAB HC COP OLDT THEAD); fin.sh C_SLOT_4 with rtdd.py/rtdd.txt as logs; hash check of the copy in 00a10dc0 (7c1c3e43...).
- C_STATIC_2 (ImeUi): generators keep/ED6/IME/mkst.py (unit, 33 thin rows, CATALOG_EDITS) and mktest.py (test of 00cb37a0), output IME/C_STATIC_2; self_C_STATIC_2.tsv, README_C_STATIC_2.in written. Build with the tool as it is, then send main the exact stop lines for 00CB2F80 and 00CB4340 and the proof that code and tables are equal there. Do not build with ED7's lmap draft before the owner has answered.
- built.sh takes the kit's own names now (KITNAMES in J/used/scan.py).
# 10:30 UTC, 2 Jan
- ORDER: C_SLOT_1 (run w/UN/trun.sh C_SLOT_1 60 in its pk gate) -> C_STATIC_1 (w/UN/C_STATIC_1, README F7/README_C_STATIC_1.in; rows 009d87f0 009d8690 009d8890 claimed) -> C_SLOT_2 -> C_SLOT_3 -> C_SLOT_4 (--harmless build) -> C_STATIC_2 ImeUi (trial unit keep/ED6/IME/unit_trial.cpp, all equal; plan sent, waits for main: lmap.py draft of ED7, claims) -> C_STATIC_3 five constants (SL1/statics.tsv).
- C_SLOT_1: tests_run/head, copies, mutations, vals json, README.in are final; left: final.py, home report, dry run.
- names2.py scan: not needed (main).

# ED6 state, 2027-01-02 10:07 UTC
Order: C_SLOT_1 (built on aa7982b162, later steps run), C_SLOT_2, C_SLOT_3, C_SLOT_4, then 0x00CB2F80/0x00CB3420 with a unit for their callers.
- C_SLOT_1: inputs F7/README_C_SLOT_1.in, vals_C_SLOT_1.json to write; w/UN/fin.sh pattern.
- C_SLOT_2, C_SLOT_3: inputs ready (w/UN/<kit>/{all,ts3,MV.tsv}); mutations run by w/SL1/mutq.sh into w/SL1/mut_2.log, mut_3.log (trial objects; repeat with the built ones).
- C_SLOT_4: 44 rows, all equal, 44 object tests PASS, mutations w/SL1/mut4.log; self lines, extra_C_SLOT_4 (DESCRIPTIVE, DIFFCOPY_REF, DIFFCOPY_OK), README_C_SLOT_4.in written. Needs: slot_copy.tsv line of main at HEAD before the build; build with --harmless and the DIFFCOPY files and a README with "Cures tried for" in the kit folder before the build.
- main's yes for the copy in 0x00A10DC0 (this address only): proof SL1/rtdd.py, rtdd.txt.
