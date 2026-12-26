# ED4 state (2026-12-26)
- E4_VARS_1, E4_CALLS_1, E4_VARS_2 landed (VARS_2 = 5be364330a). $W clean at 58b95151be.
- E4_CALLS_2: trial complete in $L/w2, 58 rows of CALLS_2/rows.txt all byte-equal (tools/own2.py). Edits: CALLS_2/apply.sh (hdr, g1..g11).
  Claim list sent to main (34 rows in no plan of C, 24 in plan files of C); $W not edited until main answers.
  Next: claims -> apply in $W -> row tests -> localmodels -> HAND/KIT/HOME_CHANGE (00419680, 00b31d10) /README -> build -> gained.py, undef.py, post2, ownlink -> hand over.
- E4_STATICS_1 (proposal sent): 13 initializer rows are byte-equal as thin rows that include their landed _$E2 row:
  0121a040 0121a360 0121a430 0121ae20 0121ae30 0121ae80 0121dfb0 0121e0b0 0121e180 0121ed80 01224070 01224240 012248d0.
  0121a6d0 needs the list constructor (differs). 0121ae20 0121ae30 0121dfb0 0121a6d0 are in plans of C (R2/R4, R2/R2).
  Others of CALLS_2/statics_rows.txt open.
- For C: 13 exit-destructor rows offered; 21 stale _$E2 lines in self_symbols.tsv to report.
- 2026-12-26 later: list A of CALLS_2 (34 rows) + CDisplayManager.h claimed. List B, CEngineInternalPrimitiveBase.h and the 13 exit functions: main asked C, wait. rows_now.txt = 24 rows without a wait.
- STATICS_1: ten rows + 21 self_symbols lines claimed. t1.py/t2.py/hdr.py = byte-equal texts of 14 more pairs (0121ae40: use the switches of 005dd670, else cl loops for ever; 0121a6d0: FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE + CLEAR_OUTOFLINE). Asked main for the claims.
- Tools: headobj.sh (HEAD objects to $L/head, clean $W), mkhand.py KEEPFOLDER KIT ED4 ROWS (KIT.tsv + HAND.tsv), own2.py, leftover.py.
