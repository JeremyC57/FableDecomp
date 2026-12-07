# runs/uBL (agent BEH42, 2026-12-07): CCreatureAction_BalverineLungeAttack ctor + ??_G onto its header, and its OnCreate caller -- READY

| address | change | grade |
|---|---|---|
| 0x008CCC70 | ctor port + respell `??0CCreatureAction_BalverineLungeAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` (row-local CSoundPair / CCombatActionBase / one-slot class) -> `??0CCreatureAction_BalverineLungeAttack@@QAE@AAVCThingCreatureBase@@0@Z` (Ego_r 0x009041F0 + FableWin 0x029F74B0; user-declared public in both type records) on engine/CCreatureAction_BalverineLungeAttack.h `_VIRTUAL_MODEL` + new add-only `_CTOR`, with the landed BanditKingAttack ctor 0x008C9410 prelude; emits `??_7CCreatureAction_BalverineLungeAttack@@6B@` with every slot as retail 0x01283A54 | RELOCATION_MATCH PASS strict, first attempt |
| 0x00907010 | CCombatSequence_ScorpionLungeAttack::OnCreate: row-local CWorld / CMainGameComponent / WorldRandomRange / CCountedPointer / SCountBlock / CSoundPair / sequence models replaced by engine/CCombatSequence_ScorpionLungeAttack.h (`_VIRTUAL_MODEL`, LastFrameUsed +0x28) over CCombatSequenceBase.h (`_ACCESSORS`), engine/CCombatAction.h (uBA's new header; an identical copy is in this run's HEADERS/), CMainGameComponent.h (`Get` / `GetConstantFPS` / `_GETWORLD`), CWorld.h, GFRandom.h; calls the ctor by its PDB spelling (was the made-up `??0CCombatAction_008ccc70@@...`); `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` as uBA (pick-any ReleaseData symeq to its owner 0x0085A640); self unchanged | RELOCATION_MATCH PASS strict, first attempt |
| 0x008CD2A0 | deleting destructor: port + respell `?CCreatureAction_BalverineLungeAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BalverineLungeAttack@@HI@Z` -> `??_GCCreatureAction_BalverineLungeAttack@@UAEPAXI@Z` (compiler-generated; Ego_d PUB32 has the ??_G, FableWin the ??_E twin), the uBA 0x008C9670 recipe on the ctor's prelude | RELOCATION_MATCH PASS strict, first attempt |

- Headers (overlay `HEADERS/`; neither in BRIEF_DEF35.md's set):
  - engine/CCreatureAction_BalverineLungeAttack.h: add-only `_CTOR` (declaration only, PDB spelling); the VIRTUAL_MODEL branch's unpinned
    `FABLE_STATIC_ASSERT(sizeof == 0x114)` pinned at its old line 52 (`FABLE_STATIC_ASSERT_AT(52, ...)`). hdrcheck2 CHANGED: default and every
    pre-existing macro `=same` (VIRTUAL_MODEL [114], PROTOTYPE [103]); includer proof 5 / 5 SAME.
  - engine/CCombatAction.h: byte-identical copy of uBA's NEW header, so this run grades on HEAD alone. Land uBA first (it also moves 0x008B3350,
    the one row the new header would flip under strict) and drop this copy.
- TABLE_CHANGES: delete `??0CCombatAction_008ccc70@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` (made-up class name; only emitter 0x00907010). The
  pointer-form line `??0CCreatureAction_BalverineLungeAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` (witness 0x0094F640) is kept: its three emitters
  0x0094F640 / 0x0094F730 / 0x008CCD70 (CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction; grep of rebuild/src) are not ported (HELD.tsv), so the respell leaves the address split as uBK left 0x008C9410. No add.
- EXPECTED_MOVES (trksim2): 0x008CCC70 split_unknown -> split_fixable; 0x008CD2A0 rtti_identified -> agree_pdb. 0x00907010 stays agree_pdb.
- Gates: strict headers + strict leaf 3/3 RELOCATION_MATCH PASS (logs/vland_s1.log; the RELOC_NAME warn is the existing 0x008B0650 binding, as uBA);
  pk_all NEQ=0 on all 3; vtgate2 GATE2 OK 3/3 (the ctor and ??_G objects: 82 slots OK against HEAD); relocation symbols (logs/relocs.txt): the ctor's
  PDB spelling is the run's own new self, ??_7 / CMainGameComponent statics existing lines; wsweep nothing missing; land_check pre (no-claim) PASS;
  no T3 line names a run row; ppcheck n/a. Header bases equal main (cmp).
- Tests: HEAD's registered standalone model tests, unchanged (0x008CD2A0's pass line `CLandscapeBackgroundPatch_008cd2a0_TEST PASS`).
- No HAND_TABLE_CHANGES, no derived `??_E` slot line, no DESCRIPTIVE_NAMES, no R522-7 in-place rename (all ports), no T3 line retired.
