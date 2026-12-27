# STATE_D2: handover of builder D2 (2026-12-27). Read this whole page; the older running log is STATE_D2_log.md

## Paths
- S=$S_DIR (the same folder as the other name of it). Lane L=$S/lanes/CD2.
- `source $L/ht.sh; export S L FABLE_EXE` sets W, LT, KITS, FABLE_EXE and CHANGES the folder. `cb.sh` / `n.sh` do the same for the build tree.
- Trees: $S/wt_gen = read-only HEAD tree at 4b37a93047, OLDER than HEAD (newer texts: `git -C $S/wt_gen show origin/FullDecomp-C:PATH`). $S/wt_cd2 = my build tree, only under build.lock. wt_coord: never switch. /home/user/FableDecomp and lane CB3: never write.
- PDBs: "$S/pdb/debug tlc". Rules: EXTRA_RULES.md (lines ~138-150: order of inline cures), docs/pipeline/ASM_RULES.md.
- Locks: build.lock (build, pre-check, kitchk), trial.lock (long trials, nice 19). 6000 MB free before a build. No full gate by the builder.
- Stop only own tasks, with TaskStop. `rm -rf` only with literal absolute paths.

## Steps of a kit, in order (model lane: $L/ld; $L/cm for a small one)
1. Claims and rows from the coordinator. Compare old drafts with the newest tree first (four old kits had landed already).
2. Lane folder: commit.txt = base commit; t/ = trial tree (include of that commit + own headers); obj/h = HEAD objects; rows.txt names.tsv flags.tsv gone.tsv.
3. Headers: mkhdr.py writes hdr/engine and t from HEAD's text, add-only, switches off by default. FABLE_STATIC_ASSERT changes with __LINE__: use FABLE_STATIC_ASSERT_AT(line, ..) as mkhdr.py does.
4. Facts: tools/srclines.py (source lines FableWin), pdbmem.py CLASS (members), cp/clsrec.py and clsrec_e.py CLASS (class records), cp/slots.py TABLE, pdbname.py LANE, exedis.py ADDR LEN, fwcallers.py and gb/callers.py (callers).
5. Trials: one.sh DRAFT "flags" ROW SYM; v.sh ROW SYM "flags" "SWITCH .."; cmpr.py. Two failed attempts on a row: leave it out and write the measured reason.
6. Tests: tests/ROW.cpp on the row's own object; run7.sh ROW..; gen.py + mut.py (deliberate errors, each must fail); hw/poison.py TESTS OBJ T_INCLUDE ROWS (needs the include folder, else cl hangs).
7. Stops before every build, on the TRIAL objects (all must be clean):
   tools/alone.py LANE; S=$L/acc python3 $S/research/access.py OBJDIR; access_def.py ROWS OBJDIR; pdbname.py LANE; $S/research/calltgt.sh KIT OBJ_NEW OBJ_OLD ROWS NAMES; calls.py OBJDIR NAMES; gained.py LANE ROWS NAMES; reach.py OBJDIR NAMES (copies against Fable.exe); localcls.py KIT; $S/lanes/GATE/alt/altstage.py (S=.. python3 altstage.py FOLDER).
8. fill.sh / fill.py -> in/KIT (rows, src, tests, hdr, names, CATALOG_EDITS, TABLE_CHANGES, HOME_CHANGE, NEW_ROWS, EXPECTED_ADD if the tracker moves). A per-row flag needs a CompilerFlags line in CATALOG_EDITS.tsv, `// Flags:` and `// Inline-budget:` in the source, the latter with N-1 and N and their byte counts.
9. homechk.sh KIT LANE $L/in/KIT OBJDIR; kitchk.sh KIT LANE (header readers with tests + trial 6b, takes build.lock).
10. New header texts to the coordinator, then C's yes. Then ONE background task per kit, timeout 7200000, never chained:
    `bash $L/tools/runwhen.sh KIT $L/x/line.sh $L/x; bash $L/tools/ct2.sh KIT $L/x > $L/x/ct2.log 2>&1` (ct2 at once: st4b is reused by the next kit; it needs obj/h, names.tsv, base.txt).
11. Read all logs: x/line.log, KIT.chain.log, KIT.step6.txt, KIT.pb.log. "STOP4 regrade", "CHAIN_STOP" and "not PASS" are stops, also when PREBDONE follows.
12. One background task: finkit.sh KIT readme_x.md; after.sh KIT LANE; homechk.sh KIT LANE $S/codex_review/kits/KIT ct2/n. Then the README tokens in codex_review/kits/KIT/README.md, copy it to b/KIT, shas.sh KIT, report. Only GATEDSHA stays open. No refill after the report.

## Lessons
- Step 4 links each test ALONE with its row: a row's own function must not be a stand-in in its test.
- /alternatename does nothing for a name that the C library defines (malloc, free, operator new and delete, _purecall ..): the test must define the function itself, with a control.
- Equal bytes do not show wrong callee names: calls.py and calltgt.sh do.
- Header readers must include rows that reach a header only through their test (inctest.py). Kits before C_CTCPLAIN_2 were not repeated with it.
- egor_obj_functions: the decorated column is the public name at the folded address, not always the function's own.
- Folded functions prove no selection; srclines.py and home_change.py decide strong or pick-any. HOME_CHANGE.tsv line for each strong home that turns pick-any (not templates, not ??_G).
- _M_allocate_and_copy is protected: switch ..ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22.
- Inline residue: plain C++, then /d2inlS<N> or /d2inlT<N> with the smallest N, then a keyword on a row-local helper only; no new keyword in a shared header.
- A test asks nothing of freed memory. Test timeouts can come from load.
- Bytes column of NEW_ROWS.tsv stays EMPTY. No game bytes in any file, log or message.
- A comment line begins with "// Flags:" only when it equals the catalog flags.

## State of the kits
- LANDED: C_CTCPLAIN_1, C_CTCPLAIN_2, C_COMBATACT_1, C_ACTPTR_2, C_ACTPTR_3, C_NAVSOUND_1 and older.
- C_ACTPTR_1 (83 rows, f533980c65 at 0a6d988277), C_APPEAR_1 (26 rows, 71c67957d7 at dadc03fe30): read; at the full gate. After C_ACTPTR_1 lands, A takes the two 0099a300 lines out of fold_list.tsv.
- C_CAMPOINT_1 (2 rows, 31c204a3c7 at ca1a37e081): accepted by C; the coordinator gates it behind C_APPEAR_1.
- C_LOCALDETAIL_1 (7 rows, lane ld/): see the last lines of this page.

## Open
- Next big list: C_SHARED_1, agents/A/for_c/SHARED_NAMES.tsv. Not begun.
- After C_GSITAB_1: 00712e40 00716b30 00716de0 get the real statics DefaultCameraTagIndex (01380c34) and CameraLine (013bad00) of NTCScriptedControl::CActionTalkBase.
- NEWROWS_1 (nr/, out/NEWROWS_1; copy in B2/drafts_wait): waits for the user's word on the bytes column. C agreed only to 0082cfd0 and 00778de0; 00778e40 007e8980 007e89e0 00751790 get no rows now.
- 00751790: a lead only, not proven: CTCLook::InitialiseConsoleVariables (tc_look.cpp 513-527), 013bad59 its static `initialised`. Stopped by C.

## What may be deleted
- After C_ACTPTR_1 and C_APPEAR_1 land: aj ac ab ar, b/ and runb_ of both (aj uses ac/t: together). After C_CAMPOINT_1 lands: cm, runb_C_CAMPOINT_1, b/C_CAMPOINT_1.
- Keep: tools hw acc r2s x5 access_def.py gb/callers.py cp/*.py ld (model lane) in/ and the readme drafts.
- Kit folders in codex_review: leave alone.

## Newest
- C_LOCALDETAIL_1: BUILT at 929e2b3ab5, pre-check PASS, stage sha 79c1357639, 7 rows + thin row 00b9c710, 5 headers, 19 files; handed back to the coordinator, waits for reading and the full gate. Only GATEDSHA open; do not fill the README again.
- D2's run ended with this report. No task of mine runs.
