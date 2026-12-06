# Agent BEH22 (2026-12-06): behaviour lane after BEH21 (worktree wt_BEH22 = HEAD 1897f50bb3)

Tools: BEH21's tools/ copied, with paths changed to agentBEH22 / wt_BEH22 and the claim and oracle tags changed to BEH22.
- New `deflink.py`: a COFF definer census. It lists defined externals with their COMDAT selection, and the duplicates a link would reject.
- New `slotderive.py`: the vftable slot (symbol, retail target) pairs of an object's `??_7` COMDATs, checked against the table.
- **git disclosure:** `naming_status.py` calls `git rev-parse` for its SUMMARY header. I run it with a `nogit` shim first on PATH
  (`$A/nogit/git` prints `nogit`), so trksim and the HEAD rec never call git.
- **git disclosure:** `land_check.py` pre reads HEAD itself (`git show`, read-only) for its stale stage. My `lcpre.sh` / `lcport.sh` drop
  the shim for that one call, because the brief asks for land_check to run and with the shim the stale stage fails ("orig differs from HEAD
  nogit"). BEH21's copies ran the same way, without a shim. That is the only place a tool of mine runs git, and I never run it myself.
- trk/rec.json was naming_status on HEAD 1897f50bb3 (built in a symlink shadow; agree_pdb 33,514). It and work/ were deleted at hand-back to save disk; trksim needs it rebuilt.

## Landing order
1. **held_rsVd** (READY): ~CThingVillage 0x0083B390 + thin `??_GCThingVillage` 0x00529A40. The four-condition R-LINKORDER-1 record is in
   its README, and DEBT.tsv has one line on 0x0083B390. It is not a T3 line's port. No headers.
   - **Changed from BEH21's graded text:** 0x0083B390 now defines exactly 0x005299C0's opt-in set, so both TUs see one CThingVillage. The
     dtor bytes are unchanged (EQ 11). Its discarded `??_G` copy is therefore **34 bytes** and calls `??3CThing@@KIXPAX@Z`; ruling 1 quoted
     36 bytes, which was BEH21's text calling the global `??3@YAXPAX@Z`.
   - **Expected stops, by design:** land_check post's pk stage and vtgate2 on 0x0083B390's object stop on that one copy:
     `NEQ ??_GCThingVillage 34 v 28 at 0x00529A40, leafref n, reach n`, and `GATE2 BAD` on slot 0 only. That copy is the DEBT line.
     Everything else on both objects is EQ / OK.
   - TABLE_CHANGES: add `??1CThingVillage@@UAE@XZ` 0083b390 (witness 00529a40); delete the made-up `?g_vtbl@@3HA` 012451bc.
     EXPECTED_MOVES: 3 moves (0x00529A40, 0x0083B390 and the vftable 0x012451BC to agree_pdb). No derived slot lines.
2. **rsW** (READY; port of T3 nf315 line 1280 + nf386 line 2872, both 0x00838BA0; independent of held_rsVd, either order).
   - Rows: 0x00838BA0 CThingGameObject::WorldUpdate self, plus its three slot-19 overrides 0x0083B9E0 / 0x0083D060 / 0x0083D700
     (HolySite / Marker / PhysicalSwitch). All are now Ego_r + FableWin `UAE_NXZ`. 4 RELOCATION_MATCH PASS, first try.
   - The `== 1` binders are `if (CThingGameObject::WorldUpdate() == true) return true; return false;`. VC7.1 probes: the one-line
     `return ... == true;` gives `sbb eax,eax` (13 bytes), and the plain return gives a tail jmp.
   - Headers (add-only, run HEADERS/): CThingGameObject.h `_UPDATESTANDINGONTHING` (protected UpdateStandingOnThing 0x00838AA0), plus
     CThingHolySite.h / CThingMarker.h / CThingPhysicalSwitch.h `_WORLDUPDATE`. None is in BRIEF_DEF18.md's set
     (COpinionReactionManager.h, fable_containers.h).
   - hdrcheck2: every pre-existing macro is =same. Includer proof: 1,762 includers, 0 DIFF.
   - TABLE_CHANGES: 2 replaces (0x006A6880 Helper1 -> CThingPhysical::WorldUpdate; 0x00838AA0 Helper2 -> UpdateStandingOnThing) and 3
     deletes (the made-up GetState lines at 00838ba0, where the PDB spelling is already tabled).
   - EXPECTED_MOVES (alone = stacked on held_rsVd): 6 moves, including 0x006A6880 (beh21 item 4) and 0x00838AA0 (nf386).
   - nf303 line 745 (0x006A6880) has no stand-in binder left after this run; the coordinator should check it.
3. **The 0x004C9030 unit: HELD (incomplete).** Triage and re-measurement are in `stage/u4C9030/README.md`; it is not a landing run.
   - rsC (0x004C9030) and rsPC (0x005296B0, 0x005297D0) re-grade at HEAD as 3 RELOCATION_MATCH PASS, pk 0 NEQ, GATE2 OK.
   - rsC's headers are rebased: CThing.h `_NOTHINGS` and the fable_containers.h `_BITSET_CTOR` diff.
   - rsPC's 0x005297D0 test is fixed to print its registered `PASS_005297d0`.
   - Correction to rsPC's TABLE_CHANGES: its first replace rewrites both QAE lines (0x005296B0 and 0x008385B0), and its second duplicates `??3CThing`.
     `TABLE_CHANGES_draft.tsv` (dry-applied) has a unit-only delete of QAE and a delete of `?FreeSelf@CThingPhysical@@QAEXXZ`.
   - Still open: 0x00838530 (CThingNoise ctor + CThingNoise.h `_OVERRIDES` for vftable slots 8 / 19 / 36), 0x00838740 thin
     `??_GCThingNoise`, 0x008385B0 Create (GetComponents onto CThing.h), and nf310 line 1017's ~CThing binders (0x00836A50, 0x004CD3E0,
     0x00838740, 0x006A5D50).
   - T3 nf437's seven rows: 0x008385B0, 0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30. None closes yet; all
     still carry row-written FABLE_FORCEINLINE helpers.

## Recipe notes
- gradeRunNew sends newpay.py's stderr to /dev/null, which hides its PassPattern assert, so a test that prints the
  wrong pattern only shows up as a behaviour FAIL. Check `grep <pattern> tests/<a>_test.cpp` first.
- apply_table keys lines by (symbol, target). replace / rewitness / delete act on EVERY witness line of the pair, and it cannot drop
  one witness. A replace onto a pair that is already tabled duplicates it without a warning. Dry-apply, then print the target's lines.
- A ??_G thin row's ctor TU and the ctor row both define the ctor (`/Gy` selection 1): a real link of the two gives LNK2005. That is the
  Option S pattern (landed 0x005298C0 has it); measure "adds nothing" against that baseline.
