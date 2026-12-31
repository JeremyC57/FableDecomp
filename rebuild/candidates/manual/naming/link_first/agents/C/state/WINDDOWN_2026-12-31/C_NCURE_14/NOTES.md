# C_NCURE_14: state when the work stopped (31 Dec 2026, lane 1)
All texts and tests are written. The kit is NOT packed and NOT built.
131 rows. Four rows of the kit went into C_ONE_16 with their finished texts: 00bef2b0 00befa20 00b2d330 00cbf9cf. Their lines are taken out of the lists here.
## Files
- e/ 131 row sources (name = address), et/ their changed or new tests, inc/ 15 shared headers, in.txt the rows, flags.tsv the compiler flags of rows that need their own (row, flags).
- lists/: HAND.tsv (row, old name, new name, target), KIT.tsv, DESCRIPTIVE.tsv, CATALOG_EDITS.tsv, the .spec.tsv of the builder, MODEL_TESTS.tsv, controls.tsv (the wrong variants that a test must reject),
  VT_GONE.tsv (both lines must stay), HOME_CHANGE.tsv (six lines, all on the MAY list), LOCAL_KEPT.tsv, order.tsv, names.tsv.
- moved/: what belongs to 00401400: README lines, table lines, SELF_MULTI_OK.tsv.
- README.draft.md (numbers of 29 December, with the four rows still in), README.source.txt (its source).
## Base
Prepared on a1bb2df794, texts compared with 355139f4fb. Order: after C_ONE_11 and after C_ONE_16.
- engine/CEngineScene.h stands on C_ONE_11's text (C_ONE_11's member RenderStats and this kit's, one text under either switch). It cannot be used before C_ONE_11 has landed.
- engine/CEngineSceneMap.h stands on the text before C_ONE_16. C_ONE_16 changes the same header (constructor of CEngineSceneGrid). `git merge-file` with the old head as base joins the two without a conflict (tried); do that, do not copy the file over.
- engine/CPersistContext.h is also changed by C_ONE_14 (another place: InitClearMode). Join the two texts, do not copy the file over.
- The other 12 headers: compare with the new head first; only added lines may differ.
## Measured (135 rows, trial objects, a1bb2df794)
- Own functions against Fable.exe with all targets: 134 equal; 00401400, whose own object is compiled alone, equal in length and text.
- Own tests: 135 of 135 PASS (107 link the row's own object, 28 stand alone).
- Step 6 ok. Used copies that differ from the home: 21, as at HEAD. Outside copies: 2,198 in 2,121 rows, 0 differ. Step 6b: 94 clashes, exactly those of HEAD, 0 new (measured on 134 rows, before 00401400 joined and 0121f86f changed).
- Controls: 842 changed texts rejected by the tests. Header proof: 37,097 rows, 0 outside the kit differ (29 December, with the old CEngineScene.h).
## Missing before a build
1. Lay the kit on the head after C_ONE_11 and C_ONE_16; join the three headers named above; compile all rows again.
2. Header proof again over all rows that read engine/CEngineScene.h and engine/CEngineSceneMap.h, with the landed texts as the old side.
3. 00401400 and 0121f86f joined after the last run of the tables, of the controls and of the kit files: run them again. Used and outside copies again.
4. Kit files: HOME_CHANGE.tsv; the new hash of 0122a20a (see below); README with the points below and the new numbers.
5. Steps 3d, 6, 6b and 7b on the trial objects; own tests of all rows; the moves MEASURED on that head, not derived; then pack.
6. The full gate, alone on the machine (`flock -x`), because of the datum witness.
## The datum witness
0122a20a only includes the file of 0121f86f. Its line in DATUM_WITNESSES.tsv holds a hash of that text. This kit changes 0121f86f, so the line needs the hash of the text in e/0121f86f.cpp, made by the tool that wrote the line; and the witness must run in the gate.
## Accepted by the coordinator
- 00401400 with 0121a7ca 01228ed8 and the thin row 0122a20a, and the text of moved/.
- The helper ReferenceDestructorIterator in 0121f86f.
- engine/CEngineScene.h as it stands here.
- The two CURE names in 00bc9c30 are unused copies as at HEAD; their cure belongs to 00bca6b0 (list of later rows).
## README needs, besides the draft
- On top: ReferenceDestructorIterator in 0121f86f: the compiler's vector destructor iterator (home 00401400, 49 bytes) has 42 bytes there without the helper, and it is used.
- The lines of moved/README_LINES.txt.
- 00bc9c30: unused copies of ??1CEngineSubPrimitiveBase and ??1CEngineSubPrimitiveSpriteTrail differ from their homes, as at HEAD.
- The line of link_order_rings.tsv with 0x00AF6B90.
- One class with C_ONE_16: the rows 00bef2b0 00befa20 00b2d330 00cbf9cf are not in this kit any more.
## Traps
- 0121a7ca 01228ed8 0122adb0 are functions, not unwind rows; ehconf.py of the packer ends in a traceback on them. 7 rows are unwind rows and none of them is renamed.
- A trial tool that skips a row whose object is younger than its source keeps an old object when a row goes back to HEAD's text. Compile with the force switch then.
- The compile script must read the `Compiler` value of the catalog (one row of C_ONE_11 has 'rtm-vs2003'); lane1_tools/comp.sh does.
