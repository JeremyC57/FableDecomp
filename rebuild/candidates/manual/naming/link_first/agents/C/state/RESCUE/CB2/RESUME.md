Reader kits (the job of 2026-12-24) go first: see STATE_READERS.md. Below: my nine resting kits, unchanged since the pause.

# CB2, resume note (pause of 2026-12-24, 04:50 UTC)

L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2, S=/tmp/claude-0/s/912842151751/scratchpad, KITS=$S/codex_review/kits, trial tree $L/t (source $L/n.sh first).
Nothing of mine runs. No gate, build or pre-check is open. Base of the last builds: origin/FullDecomp-C 05f6bf2966; trial tree and wt_cb2_h stand at fbdbb63ea5.
Working notes: $L/STATE.md. All changes of the trial tree against fbdbb63ea5: $L/trial_tree.patch.

## Start again
1. In $L/queue.txt remove the first line (`STOP`), then: `(setsid nohup bash $L/q.sh >> $L/q.out 2>> $L/q.err < /dev/null &)`. The queue file, in order:
```
STOP
C_TABLES_A ta_all.txt ta_ren.txt ta_pairs.tsv ta.patch
C_RES_2 r2_all.txt r2_ren.txt r2_pairs.tsv r2.patch
C_SIMPLEPOOL_1 pool_all.txt pool_ren.txt pool_pairs.tsv pool.patch
C_CLOTHSIM_1 sim_all.txt sim_ren.txt sim_pairs.tsv sim.patch
C_SHAPES_1 sh_all.txt sh_ren.txt sh_pairs.tsv sh.patch sh_pkd.tsv
C_QUADRICS_2 qd_all.txt qd_ren.txt qd_pairs.tsv qd.patch
C_IPRIM_3 ip3_all.txt ip3_ren.txt ip3_pairs.tsv ip3.patch
C_BILLBOARD_1 bill_all.txt bill_ren.txt bill_pairs.tsv bill.patch
TRY cn cncmp
```
2. Watch `gates.out q.out q.err bk_*.out` in $L for `^PASSED|^STOPPED|^PRE6|^BK STOP|Traceback`.
3. After PRE6 OK, per kit: `env -u CB2_ENV bash $L/tools/facts.sh K` (background); `bash $L/tools/usedchk.sh K` (CB1's usedcopies.py; written today, not yet run); fill the README in $L/extra/K and copy it to $KITS/K; local_models.py, samefile.py, sigchk.sh, heldchk.py; FILES.tsv unchanged upstream; hashes.sh K; sha to main BEFORE the gate; after the OK `gate.sh K`.

## Finished: gate passed, sha given, with main for landing
C_CHUNKEDFILE_1 e196168c81, C_CHUNKEDFILE_2 f27e735b5f, C_CMAPSIG_1 8ed5c87472, C_MORPHSORT_1 39e5106fe3, C_CMHOMES_1 ce19e53907, C_LOCALBODIES_2 c18aa75a52. The queue commits of all are on FullDecomp-C. Their run_ folders stay until main says landed.

## Open kits (no sha given for any of them)
**C_TABLES_A** (31 rows). Last step: the pre-check of the 30-row build stopped in step 6b (two clashes, one used copy that differs). Cure is in ta.patch: 0x00A84EE0 and 0x00A84F00 include the file of 0x00A79A30, that row got six class switches (claimed). Trial tree: 3 rows equal Fable.exe, table 0x0129DE04 right, usedcopies clean, test of 0x00A79A30 passes. Tracker after step 4w and step 7b were clean for the 30 rows. The stage in $KITS is the old 30-row build, marked DRAFT.
  Next: build (first in the queue). README: clash and cure are written; open placeholders BASEHASH SLOTSOLD SLOTSNEW SELECTION HEADNEQ OUTSIDE VTAB SIGS BUILT; say why logs/precheck.log ends in "CHAIN_STOP tracker" (LAND_PRE leaves out step 4w; dw_trk.py runs 4w and 8 afterwards). Check that every ??_G copy called unused is so. Gate waits for main's reading.
**C_RES_2** (15 rows). Last step: the build stopped before the compile, because 0x00ABEF60 and 0x00ABF0C0 include the file of 0x00ABF100; both are in r2_all.txt now. No stage in $KITS.
  Next: build (second). README: say that the text of these two rows is unchanged and why they are in; "13 rows" becomes 15; placeholders BASEHASH SELECTION NOWNEQ HEADNEQ OUTSIDE VTAB LOCAL BUILT TESTS EXTRAOPEN. Look at the copies in 0x00BFBD20 0x00BFAD90 0x00BFA2A0.
**C_BASECLASS_1** (17 rows, 15 with changed text). Built at 05f6bf2966, tests 15/15, LAND_PRE chain passed (KIT_C_BASECLASS_1_PRECHECK_PASS 04:44); I stopped the later steps (pk, 4c, 4d, 6b, 7b) for the pause. Stage in $KITS is complete, marked DRAFT.
  Next: if none of its files moved upstream, only the pre-check again: `(setsid nohup env CB2_ENV=$L/g.sh flock $L/G.lock bash $L/tools/pre6.sh C_BASECLASS_1 $L/w_C_BASECLASS_1 >> $L/bk_C_BASECLASS_1.out 2>&1 < /dev/null &)`. README placeholders BASEHASH STRONGDEF HEADNEQ VTAB BUILT SIGS LOCAL OUTSIDE; condition: 0 other strong definitions of the 17 names.
**C_SIMPLEPOOL_1** (13 rows). Not built. Include proof done: 637 rows, 0 differing lines. No outside definer of the 13 names. Next: build (third). README placeholders BASEHASH INCL SELECTION STRONGDEF HEADNEQ VTAB SIGS BUILT LOCAL OUTSIDE.
**C_CWADFILE_1** (new, from table kit OTHER; 20 rows + engine/CWADFile.h, all claimed; may stand alone, main agreed). Unit 0x00A39B40 and 19 thin rows, all equal Fable.exe in the trial tree, class table 0x0129CF8C right, 20 tests pass (four rewritten: 00a39c10 00a39c80 00a39cc0 00a39dc0). Files: wad_all.txt, wad_arg.txt (ADDR=name), wad_files.txt, wad.patch, compare folder wadcmp, original texts later/wad.
  Names: 0x00A39CC0 Open -> InternalOpen, 0x00A39DC0 -> Open, Clone and GetPosition typed. Callers: 0x00A39CC0 is called only at 0x00A39DAE (constructor 0x00A39D80) and 0x00A39DC0, both in the unit; 0x00A39DC0 stands only in slot 1 of the table (0x0129CF90). Binders: reloc_bindings.tsv lines of 00a39d80 (?Open@CWADFile@@QAE..., 00a39cc0) and 00a39dc0 (_ForwardTarget_00a39cc0).
  To do: wad_ren.txt and wad_pairs.tsv (mkpairs.py was not run yet), include proof, neq_new, README with this caller list, queue line.
**Table kit OTHER** (oth_all.txt, 40 rows, claimed). Done in the trial tree: CHandleBasedMemoryPool, CRenderManagerCore/CSystemFont, CEngineSceneEnumeratorResetVisibilityRatio, CNavigatorManager, CParticleSimulationRenderData, C3DAnimationStats. Open: 009826d0 with 009821e0; 00a3ae70 00a3aea0; 00ab64e0; 00ab7850; the stand-in slots 00a1bfc0 00a18f00 00a18f20 00a19ac0 00ab4700 00a66ac0 00ab7900 00ab7930 00ab7940 (claimed today with four headers: one opt-in each, off by default, whole virtual list); 00a2aa80 00a39d80 00ab5fa0 00bcd7c0 00bddfb0; 009b0470. No patch, pairs or README yet. Over 80 rows: split.
**C_PRIMHOMES_1** (28 rows). Texts done, not built; waits for C_RES_2 and C_IPRIM_3 to land. To do: patch (leave out the EnumerateScene opt-in of engine/CEngineScene.h, it belongs to OTHER), include proof for nine headers, sigchk, README placeholders.
**Prepared, queued after these, not built on the newest base**: C_CLOTHSIM_1 (14), C_SHAPES_1 (23, needs main's word for two PK_DEBT copies in 0x0096C2E0), C_QUADRICS_2 (20), C_IPRIM_3 (27, before PRIMHOMES), C_BILLBOARD_1 (8, main reads README before the gate). Stages of older builds of SHAPES, IPRIM_3 and BILLBOARD in $KITS are out of date.
**Waiting for a landing**: C_CLOTHREF_2 (C_CHUNKEDFILE_2), C_VTCURES_2 (PRIMHOMES), C_BANK_1 (0x00415C10 of CALLERNAMES_5), then 00a6a330 00a6a360.
**Texts begun**: (C_CALLERNAMES_5 given to CB4) C_LIBPK_1 (40), then B's drafts (smaller first).

## Questions for main
- Is C_CHUNKEDFILE_2 landed for good, so that C_CLOTHREF_2 can be built?
- Has the readers' work changed names or claims in the kits above? Then I need the list before the first build.
- C_SHAPES_1: the two PK_DEBT copies in 0x0096C2E0 (asked again with its sha).

## Claims
All rows and headers named above are claimed for C; `python3 $L/tools/claims.py ADDR...` and `hclaims.py engine/X.h` show it. No claim is missing for the queue.
Rechecked today: no row of the lists has no claim. Nine rows also have an older line of A or B next to C's; for the three I read (00756d00 004c2dd0 00bacdd0) C's line says given or released by A. The other six, not read again today: 007560c0 007563e0 004c20d0 004c2110 00b94d30 00b9ab30.
- Added by main: C_CHUNKEDFILE_2 landed; C_CLOTHREF_2 can be built (question 2 answered).
- 2026-12-25 (main): C_PRIMHOMES_1 loses 0041be50 0041c4a0 0041c500 to CB1's C_PRIMHANDLE_1 (drafts stay in place, CB1 reads them). The rest of C_PRIMHOMES_1 later, from the head AFTER that kit landed.
- 2026-12-25 (main): 005bb9e4 005bb32e also leave C_PRIMHOMES_1 for CB1's C_PRIMHANDLE_1. 00740040 claimed for C_MODEDEL_1 (35 rows).
