# Agent BEH30 (2026-12-06): behaviour lane after BEH29 (worktree wt_BEH30 = HEAD 19be25b621)

Tools: BEH29's tools/ copied, repointed to agentBEH30 / wt_BEH30, claim tag BEH30; new cmpall.sh (cmp.sh per row with the run's HEADERS as overlay).
git: I ran none; naming_status ran with the `nogit` shim; lcnc.sh drops the shim only for land_check's own read-only `git show`. Every compile / grade /
land_check / tracker call waited on $S/LANDING_IN_PROGRESS (DEF24's 22:27 landing held my first compile until it cleared). ppcheck: not applicable (no
new Alloc row; every row is a landed row re-landed; leaf / pk / relocations checked by post2.sh). Base check before hand-back: every run's orig/ source,
HEAD test and overlay-header base equals the main repo's current file; T3_PORT_QUEUE.tsv equal; reloc_bindings.tsv differs by 4 DEF24 lines, none of
mine; every TABLE_CHANGES delete is still present in main, neither DERIVED add is.

## Landing order (all four stand on HEAD alone and touch disjoint rows / headers / table lines; RESULTS.tsv = ACCEPT for every row)
1. **runs/uMZ** -- T3 nf437 x3: 0x009547D0, 0x00954E30, 0x00954B50 onto the shared headers, selves respelt to their Ego_r + FableWin names; RELOCATION_MATCH +
   PASS strict x3. Headers: add-only CAIStateGroup_MazeTutorialBattleRespondToLightning.h `_FINDHITEVENT` (two asserts pinned AT their old lines) and
   CAIStateGroup_MazeTutorialBattleTeleport.h `_ISRUNNABLE`. TABLE_CHANGES 8 deletes; DERIVED add FindHitEvent -> 0x00954C60. EXPECTED_MOVES: 0x009547D0,
   0x00954B50, 0x00954E30 rtti_identified -> agree_pdb; 0x00954C60 split_fixable -> agree_pdb.
2. **runs/uNF** -- T3 nf437 x2: 0x0089BB30 (self unchanged), 0x0093B8B0 (self -> ?IsStillRunnable@CAIStateGroup_SeekEnemy@@ABE_NXZ); RELOCATION_MATCH + PASS
   strict x2. Header: add-only CTCPerceiveThing.h `_GETFRAMESSINCEDIRECTLYPERCEIVEDTHING_INLINE` (outside my named set; not in BRIEF_DEF24's set). TABLE_CHANGES
   1 delete (the made-up literal name); HAND_TABLE_CHANGES its descriptive_names.tsv line. EXPECTED_MOVES: 0x0093B8B0 -> agree_pdb; 0x012925B8 leaves the
   tracker (a literal).
3. **runs/uFE** -- 0x00957B80 is CAIStateGroupBehaviourBase::UpdateFocusAttentionOnThingEmote, not HandyMan::IsRunnable (README: Ego_r order + both PDBs +
   body); RELOCATION_MATCH + PASS strict; relabel.tsv; add-only CAIStateGroupBehaviourBase.h `_UPDATEFOCUSATTENTIONONTHINGEMOTE`. DERIVED add
   UpdateFocusAttentionOnThingActive -> 0x009578A0. EXPECTED_MOVES: 0x00957B80 standin -> agree_pdb.
4. **runs/uGW** -- 0x00661ED0 free stand-in -> ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ, binding GetWorld; RELOCATION_MATCH + PASS strict
   with a new test (HEAD's called the free stand-in). TABLE_CHANGES 1 delete. EXPECTED_MOVES: none (0x004C7AA0 waits on 0x00834760; 0x00661ED0 on its callers).
   **Needs the ruling**: the real land_check holds it on T3 nf305 (a line about its binders); pre PASSES with nf305 skipped.
Checks per run (READMEs): hdrcheck2 default + every existing macro `=same`; includer proofs 10 / 95 / 7 includers, 0 DIFF; pk 0 NEQ on all 7 rows; vtgate2
GATE2 OK 7/7; relocation symbols reviewed (only established bindings plus the two NOBIND adds, carried as DERIVED); land_check pre (no-claim copy) PASS x4
(T3PORT: uMZ nf437 x3, uNF nf437 x2, uGW nf305).

## T3 lines a run ports
- nf437 (`family`, T3_PORT_QUEUE.tsv line 3083 at this HEAD; the line names 0x008385B0 landed under BEH24 plus six): uMZ ports 0x009547D0 / 0x00954E30 /
  0x00954B50, uNF ports 0x0089BB30 / 0x0093B8B0 (each run's T3_PORTED.tsv). The real land_check holds on all five (the line's unit column names them):
  drop them from the line or skip them. The line stays open on **0x0089B780** alone (HELD); close it when that row lands.
- nf305 (line 907, 0x00661ED0): not ported -- uGW ports the row, the line is about its three binders (ruling).

## Recipe notes
- The nf437 Maze rows port cleanly onto the `_VIRTUAL_MODEL` class headers + CThing.h GetTC/PeekTC expanded; the interface-8 temporary of 0x009547D0 is
  CTCTargetingAI::SetScriptTargetOverride (expanded); the targeting slot 29 is CTCTargetingBase::GetPBestEnemyCreatureForAttack.
- A temporary CIntelligentPointer<CThing>(p) VC7.1 leaves out of line in an IsRunnable-sized TU: FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR (0x00954E30,
  0x00954B50).
- `(float)(a - b) > fps * t` evaluated the global before the calls; a named float local for the left side gives retail's `fild [tmp] ; fild [g] ; fmul`.
- A row-local CCharString temporary built before the argument pushes is a named local (0x0089BB30).
- A made-up data global over a .rdata float is a literal: check its bytes (0x012925B8 = 15.0f).
- A self respell off a free stand-in whose HEAD test calls the stand-in needs a new test (LINK_FAIL otherwise); keep the registered PassPattern.

## Not reached / held (HELD.tsv)
0x0089B780 (nf437's last row), 0x00834760 (0x004C7AA0's last made-up binder; its call is GetWorld + CWorld::GetGameLODCentre, not a camera), 0x0083C800 /
0x0083CA90 CThingSwitch ports, 0x0074BAA0, 0x00849700 / 0x00849380, the behaviour pool: not started for context.
RULINGS_NEEDED.tsv: 1 (uGW / nf305). HEADER_REQUESTS.tsv: none. DESCRIPTIVE_NAMES.tsv: none (every new name is in Ego_r + FableWin, except the FableWin-only
inline bodies GetFramesSinceDirectlyPerceivedThing, CTCMoneyReceiver::SetAmountOfMoneyWanted / StatGetInterfaceType, CThing::GetTypeFlags: one PDB, as allowed). NAME_FIXES.tsv:
11 lines (9 done here, 2 open). R522_7.tsv: none.
Headers touched: CAIStateGroup_MazeTutorialBattleRespondToLightning.h, CAIStateGroup_MazeTutorialBattleTeleport.h (uMZ), CAIStateGroupBehaviourBase.h (uFE) --
my set; CTCPerceiveThing.h (uNF) -- outside the named set, not in BRIEF_DEF24's. Used read-only: CThing.h (no macro added), CThingCreatureBase.h,
CThingAICreature.h, CAIStateGroupBase.h, CAIBrain.h, CAIStateGroup_MazeShieldedChase.h, CAIStateGroup_MazeBase.h (both), CAIStateGroup_SeekEnemy.h,
CTCBoss.h, CTCTargetingAI.h, CTCTargetingBase.h, CIntelligentPointer.h, CCombatManager.h, CWorld.h, CMainGameComponent.h, NCreatureAI.h, ThingAlive.h,
CScriptThing.h, CGameScriptInterface.h, CDefPointer.h, CMazeBattleDef.h, CDefClassBase_GetSubDef.h.

## Hand steps / caveats for the coordinator
- uFE: relabel.tsv fixes the catalog name only; the row and test files still read `CAIStateGroupHandyMan_IsRunnable_00957b80*` (rename to
  `CAIStateGroupBehaviourBase_UpdateFocusAttentionOnThingEmote_00957b80*` if the landing renames files).
- No cumulative trksim was run: the four runs share no row, header or table line, so the expected moves are the union of the four EXPECTED_MOVES.tsv.
- uMZ 0x00954B50 (post-advisor fix, comment-only, re-graded RELOCATION_MATCH PASS strict, pre PASS again): its object emits the shared header's
  ??$GetSubDef@VCMazeBattleDef@@@CDefClassBase@@... body as a pick-any COMDAT (llvm-nm), as 0x00956060 does; pk EQ.
- uNF CTCPerceiveThing.h comment address corrected to 0x0093B99E (comment-only; diff regenerated).
- Checked from retail after the advisor review: Teleport vtable 0x0128C2D8 slot 11 = 0x00954B50; 0x0091B170 has the same call/jmp shape as 0x00957B80.
