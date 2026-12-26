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
- 2026-12-26 04:30: E4_CALLS_2 = 57 rows, building on 9c166a86a3 ($L/run_CALLS2.log). Fixed: 0094b740 on CTCGatherPointBase.h + CIntelligentPointer.h, 005bcafe, 00ae8810 (g12.py), MODEL.tsv 00419680, RESIDUAL_OK.tsv.
- E4_STATICS_1 = 72 rows (rows.txt; s1 s2 s3 hov k5 .py, estale21.txt = table lines only); all texts byte-equal in $L/w2. Build on the commit after C_PRIMTAB_2. Waiting for C: 0055bb40 0067f810 00699bf0 008cff60 0122a1c0; asked main: 008d0110 00b81d60.
- then E4_INVSTAT_1 (22 rows: 01229030 01229060 0121ae20 0121ae30 005d9320 005d94b0 005d95c0 005d9630 005d96a0 005d96f0 005d9710 005d9730 005d9790 005d97b0 005d97d0 005d99b0 005d99d0 005d99f0 005d9b30 005d9b50 005d9b70 005d9c60 + engine/CTCInventoryItem.h)
- then E4_STATICS_2 (k1 k2 k3 k4 .py + 01224140 0122a820 00769270; CAFile.h stays claimed by C: tell main when ready)
- then PGuiDef group as own kit (10 rows + 0121a360 + CPlayerGui.h) when C agrees.
- New tools: varuse.py ADDR=NAME (all users of a variable from the image), varcheck.py.
- RegisteredComponentsByType (0x013B8C28) is private in the PDB, 17 rows bind it public through engine/CAnimationEntry.h: whole group later, 01229120 taken out of STATICS_1 (73 rows).
- E4_GUIDEF_1 = 13 rows + 0121a360 + CPlayerGui.h (also 00439070 0043b570 00444f20, which bind the public spelling).
- After the five kits: DOUBLE_NAMES/ (order: wrong name, class/namespace, type, stand-in; whole addresses; none with rows of C; row list of each kit to main first).
- E4_CALLS_2: last rebuild on 6d3f316d06 ($L/run_CALLS2.log); after it post2.sh, ownlink.sh, gained.py, then hand over.
- E4_STATICS_1: HAND/KIT/MODEL/SELF_MULTI_OK/meta/others/notes ready in STATICS_1/ (73 rows); still to do in clean $W: apply.sh -> row tests, localmodels, edits.patch, build. Needs EXTRA_MOVES for the _$E2 rows (split_unknown -> standin).
- E4_GUIDEF_1/g1.py: header (private), 00438770 (needs its local CScreenMessage), 00438990 00438a20 01228b70 + header users byte-equal; open: 004387f0 0043a380 00438aa0 0043a080 (shared NPlayerGui_CStatBar.h / CDrawQuestInfo.h exist).
- 05:10 E4_CALLS_2 HANDED OVER (base 6d3f316d06).
- E4_CALLS_2 reviewed by main, goes into the queue (main checks the LNK2005 pair in the gate's output).
- LATER LIST: RegisteredComponentsByType group = 0x01229120 + the 17 rows that bind it public through engine/CAnimationEntry.h, one kit (main agreed).
- main: do not edit in a tree while its build runs (orphan_check.py / ppcache.py stop with "the tree CHANGED"; 3d380b85f2). Leave functions behind 0x008FD1B0..0x009034F0 and all alignment questions alone (owner decides).
- STATICS_1: base for build 5234740ac4 or later; edits applied in $W; row tests 52/52 PASS; open: 0053d970 (try the shared NUISystem_CMenuEntry.h instead of a new local CHoverable), 012289b0 (shared CArray.h).
- E4_CALLS_2 LANDED (30287c64a0). E4_STATICS_1 build started 05:2x on d6641633a1 (run_ST1.log).
- 05:36 E4_STATICS_1 rebuilt on da2bb65fc5 (CENSUS_OWN flag in STATICS_1/, prep 0 left).
- E4_GUIDEF_1: g1.py complete, all 14 rows byte-equal in w2 (CPlayerGui.h lines private). Next: kit files (meta: 0121a360/01228b70 table lines), then build after STATICS_2.
- E4_STATICS_1 is 71 rows now (01224070, 01224240 out, reasons in notes.md); third build started 05:4x on b5e48ec617
- 05:34 main/owner: end after E4_STATICS_1; no other kit starts. Save everything + RESUME.md in keep/ED4.
- E4_STATICS_1 handed over (71 rows); ED4 ends. See RESUME.md.
