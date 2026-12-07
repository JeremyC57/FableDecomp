# Agent BEH39 (2026-12-07): behaviour lane after BEH38 (worktree wt_BEH39)

Tools: BEH38's tools/ copied and repointed (agentBEH39 / wt_BEH39 / claim tag BEH39); new tools/pooltri.py / pooltri2.py (pool vftable-slot triage on the worktree HEAD),
tools/mkpay2.py + tools/gb.sh (batch payload, strict vland, vtgate2). git: none run (naming_status under the `nogit` shim; lcnc.sh drops it for land_check's read-only
`git show`). Every grade / land_check waited on $S/LANDING_IN_PROGRESS (never present during this session). oracle_from_exe.py writes to $S/batch/ (BRIEF_COMMON's path); each
oracle was moved into $A/work/ at once. No header outside the BEH set edited; none of BRIEF_DEF32.md's headers (NUISystem, CCountedPointer.h, CTCHeroExperience.h, CTCInGameMenu.h)
touched (uCP only reads CCountedPointer.h through its existing `_RESET_CAMERA_DECL`).

## Landing order (disjoint rows, disjoint headers; each run stands on HEAD alone; any order works; each runs/<run>/HEADERS/ is authoritative, $A/HEADERS does not exist)
1. **runs/uCP** (ACCEPT x1, READY; land_check pre no-claim PASS) -- scope 1: 0x0097DA40 AIAction_CombatPerformActionAndWait self port + respell to the PDB
   `?AIAction_CombatPerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCombatActionBase@@_N@Z` (landing beh38 ruling 3). No TABLE_CHANGES, no move.
2. **runs/pP1** (2 new pool rows, READY, batch form batches/p1) -- 0x0090279B MazeTutorialBattleRespondToLightning::Alloc, 0x00902A0E HoverHornetQueenTakeDamage::Alloc. No header.
3. **runs/pP2** (1 new pool row, READY, batch form batches/p2) -- 0x008FFE58 ThrowLogsOnFire::Alloc; add-only CAIStateGroup_ThrowLogsOnFire.h `_R1_DECLS`, CAIStateGroup_MoveGoodsBase.h `_ALLOC_DECLS`.
4. **runs/pP3** (1 new pool row, READY, batch form batches/p3) -- 0x00902E75 VersusRockTroll::Alloc; add-only CAIStateGroup_VersusRockTroll.h `_R1_DECLS`.
No HAND_TABLE_CHANGES (no TABLE_CHANGES at all). Derived `??_E` slot lines: none for uCP (no vftable); not derived for pP1-pP3 (any would be `??_E` lines, never applied). DESCRIPTIVE_NAMES: none (every emitted name a two-PDB spelling; one-PDB inline names in uCP: PeekPCurrentAction, SetAsPerformAction, CAIStateGroupBase::GetCreature, all FableWin).
Base check (read-only cmp with /home/user/FableDecomp at hand-back): uCP orig/, all 13 headers the four runs read or overlay, and the 0x0097DA40 binding lines are unchanged in main; no pool row of these runs is landed there.
EXPECTED_MOVES: none in any run (uCP simulated: 0x0097DA40 stays split_fixable, 7 spellings, until its binders are ported; pool rows inferred, not simulated: agree_pdb by their binding lines already, trksim2 does not register new rows from the worktree's 6-column pool manifest lines).

## Gates
- uCP: strict headers + strict leaf RELOCATION_MATCH PASS (first attempt); relocation-symbol check logs/relocs.txt (8 existing binding lines); pk_all EQ=2 NEQ=0; vtgate2 GATE2 OK
  (vacuous); land_check pre (no-claim) PASS; trksim2: no move; no header (hdrcheck2 / includer proof n/a); ppcheck n/a.
- pP1-pP3 (new rows): vland strict headers + strict leaf, test PASS, no WARN / RELOC_IDENTITY; relocsym2 OK (operator new, base ctor, own vftable: all existing lines); vtgate2
  GATE2 OK on every emitted table; pk_all NEQ=0 (nothing to symeq); ppcheck 0 ctor declarations (R1 implicit, R1_CTOR_FLAGS both compiler-generated); hdrcheck2 default and every
  pre-existing macro `=same` (pP2, pP3), includer proofs 9/9 and 1/1 SAME; land_check pre n/a (no orig/: RULINGS_NEEDED line 1); trksim2 no move.

- Pool rows were taken cheapest-unblocked (rows with no non-PDB vftable slot), not smallest-first; the 13 NCreatureMode rows and the granted CAnimFilter headers are untouched.

## Recipe notes
- 0x0097DA40 on shared headers needs no register workaround: GetCreature() (CAIStateGroupBase inline through CAIBrain::GetCreature) and the inline Ego_r PeekPCurrentAction
  (CThingCreatureBase.h `_ANIMATION`) give retail's reload pattern at every use; campfire_types.h `FABLE_RETAIL_CBRAINOUTPUT_ONLY` without `_INLINE` = out-of-line ctor + inlined
  implicit dtor, exactly retail. Siblings 0x0097D8B0 / 0x0097D980 / 0x0097DB70 are PDB-spelt but still on row-local models: the same port recipe should fit them.
- Pool triage (tools/pooltri2.py): a slot is a problem when its bound self is not a PDB spelling (pooltri.py's tracker-status test over-flags split selves such as 0x008FCEC0,
  whose self is the PDB Initialise). Seven pool rows had no non-PDB slot: four landed here, 0x009032BC is NF532-4-held, 0x00902180 / 0x00902C83 need base virtual models.
- An inline R1 Alloc whose base ctor is user-declared needs that ctor DECLARED in the base header; otherwise VC synthesises and inlines it and the call relocates to the
  grand-base ctor (RELOC_CONFLICT WARN, bytes still equal). MazeBase: its CIntelligentPointer<CThing> member (MAZE_TUTORIAL_PASS29 + CINTELLIGENTPOINTER) keeps the implicit ctor out
  of line, as retail; MoveGoodsBase: declare it (`_ALLOC_DECLS`).
- vtgate2 on inline Allocs exposes base-header access bugs (MoveGoodsBase Cleanup protected vs PDB public): fix them as add-only opt-ins, the `#else` keeping the old tokens.

## Not done / held (HELD.tsv)
for_each family (held on a conservative reading of landing beh38 ruling 1 plus context, not blocked: a header grant settles it), 0x00856E10 (no manifest row), SetKiller + OnDie (uSK still current), the rest of the pool (slot-self ports first; leads in NAME_FIXES), scope 4.
Workspace kept small: lvw_*, lc/*/headwd, trk/ and work/trk_* deleted after the gates (tools/headrec.sh regenerates them); work/ keeps the oracles (bytes; outside the run dirs).
