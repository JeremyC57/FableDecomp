# runs/uBA (agent BEH42, 2026-12-07): the BanditKingAttack family onto the shared headers -- READY

| address | change | grade |
|---|---|---|
| 0x00906C60 | CCombatSequence_BanditKingAttack::OnCreate: row-local CCombatSequenceBase / CCountedPointer / SCountBlock / CCharString / action models replaced by engine/CCombatSequence_BanditKingAttack.h (`_VIRTUAL_MODEL`) over engine/CCombatSequenceBase.h (`FABLE_RETAIL_CCOMBATSEQUENCEBASE` + `_ACCESSORS`), the new engine/CCombatAction.h and engine/CCreatureAction_BanditKingAttack.h (`_VIRTUAL_MODEL` + `_CTOR`, the landed 0x008C9410 prelude); calls the ctor by its PDB spelling (was the made-up ...JJ form); self unchanged | RELOCATION_MATCH PASS strict, first attempt |
| 0x00906E40 | CCombatSequence_BanditKingSpinAround::OnCreate: the same port on engine/CCombatSequence_BanditKingSpinAround.h (`_VIRTUAL_MODEL`) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008C92C0 | CCreatureAction_BanditKingGetHit::FinishAction: row-local models replaced by engine/CCreatureAction_BanditKingGetHit.h (`_PROTOTYPE` + new add-only `_FINISHACTION`) over engine/CCombatAction_GenericStrikeResponseBase.h (`_TYPED`: PThingThatHit +0x114 was the stand-in member PAttacker; `_FINISHACTION`; `_DEFAULTCTOR` for the header's inline default ctor) and the BanditKingAttack prelude; engine/ThingAlive.h IS_THING_ALIVE; calls the ctor by its PDB spelling and 0x008C7E50 by its landed self `CompareActorRotations` (was `IsHitFromBehind`); self unchanged (Ego_r 0x00900B50 + FableWin 0x02A09630) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008C9670 | deleting destructor: port + respell `?CCreatureAction_BanditKingAttack_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BanditKingAttack@@HI@Z` (free __fastcall stand-in, one-word row-local class) -> `??_GCCreatureAction_BanditKingAttack@@UAEPAXI@Z` (the compiler-emitted member of the header class; the uSI 0x008CC410 recipe on the landed Clone 0x008C97E0 prelude text verbatim) | RELOCATION_MATCH PASS strict, first attempt |
| 0x008B3350 | std::vector<CCombatAction>::_M_insert_overflow: the row-local `class CCombatAction` (identical text) replaced by `#include "engine/CCombatAction.h"` (same-run move: with the new header present, strict headers flags the row-local class -- this row's only SHARED_HEADER_AVAILABLE warning, so it would otherwise flip from strict-clean to HEADER_POLICY); the Leaf line now gives the full self (was its prefix, strict leaf LEAF_MISMATCH); self unchanged | RELOCATION_MATCH PASS strict |

- Headers (overlay `HEADERS/`; neither is in BRIEF_DEF34.md's set; no DEF35 brief was published, and neither is a *Def* / CCountedPointer / NUISystem / stlport header):
  - **NEW engine/CCombatAction.h**: Ego_r type 0x25E53 + FableWin type 0x2826D: sizeof 8, one public member `CCountedPointer<CCombatActionBase> CreatureAction`;
    both PDBs mark ctor / copy ctor / dtor / operator= "public compiler-generated", so none is declared (R1). No includer at HEAD.
  - engine/CCreatureAction_BanditKingGetHit.h: add-only `_FINISHACTION` (declaration only, public virtual, PDB spelling; the `_PROTOTYPE` assert is pinned
    `FABLE_STATIC_ASSERT_AT(12, ...)`, so the line move is harmless).
  - hdrcheck2: NEW x1; CHANGED x1 with default and every pre-existing macro `=same`; includer proof 2 / 2 SAME (logs/incproof_pp.txt).
  - Row-local CCombatAction definitions at HEAD: 21 rows in rebuild/src. Strict recheck with this overlay: 0x008B3350 flipped (its only warning; moved in
    this run); the other 20 already grade HEADER_POLICY under strict at HEAD (18 define a row-local CCombatSequenceBase, 0x008B0750 / 0x008B0780 a
    row-local CCombatActionBase; sample rechecked 0x009068A0 / 0x009066C0 / 0x008B0750 / 0x008B0780), so the new header adds one warning line to each
    and flips none. Moving them is the CCombatSequence OnCreate follow-up (RULINGS_NEEDED). Header bases equal main (cmp).
- TABLE_CHANGES (2 deletes, both witnessed by 0x008C92C0, a run row):
  - the made-up ctor form `??0CCreatureAction_BanditKingAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@JJ@Z` (its three emitters are this run's
    three callers; grep of rebuild/src: no other). 0x008C9410 then carries only its PDB self spelling.
  - `?IsHitFromBehind@@YI_NPAVCThingCreatureBase@@PAVCThing@@@Z` -> 0x008C7E50, a second spelling of that address (only emitter 0x008C92C0); the run calls the
    landed self `?CompareActorRotations@@YI_NPAVCThingCreatureBase@@PAVCThing@@@Z`, as the other three callers do.
- EXPECTED_MOVES (trksim2): 0x008C9410 split_fixable -> agree_pdb; 0x008C9670 rtti_identified -> agree_pdb; 0x008C7E50 split_unknown -> agree_unverified
  (one spelling left; CompareActorRotations is a landed descriptive name with no PDB symbol and, as far as I can see, no descriptive_names.tsv line: NOTES).
  The three ported callers stay agree_pdb.
- Gates: strict headers + strict leaf 5/5 RELOCATION_MATCH PASS (logs/vland_s5.log; the RELOC_NAME warn on `?OnCreate@CCombatSequenceBase@@UAEXXZ` ->
  0x008B0650 is the existing binding line witnessed by 0x009067B0, catalog label of the folded body); pk_all NEQ=0 on all 5 (PK_post.tsv) -- the first grade
  showed NEQ=1 on both OnCreate rows: the pick-any `?ReleaseData@?$CCountedPointer@VCCombatActionBase@@@@QAEXXZ` (table address 0x0085A640) differed from
  its owner row's copy (symeq: the two zero stores swapped, as the landed 0x009068A0's copy); `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` in both rows makes
  the copy symeq to the owner (9f0e4646c426 = 9f0e4646c426) with the leaf unchanged; vtgate2 GATE2 OK 5/5 (0x008C9670 emits `??_7CCreatureAction_BanditKingAttack@@6B@`,
  81 slots as retail 0x01281B0C); relocation symbols (logs/relocs.txt): every target an existing line, a self or a TABLE_CHANGES line; land_check pre
  (no-claim) PASS (logs/land_check_pre_noclaim.log); no T3 line names a run row; ppcheck n/a (no Alloc row).
- Tests: HEAD's registered standalone model tests, unchanged (0x008C9670's pass line is `CLandscapeBackgroundPatch_008c9670_TEST PASS`). The 0x00906C60 /
  0x00906E40 tests embed a verbatim copy of the old row body (row-local models and the JJ ctor declaration, stubbed in the test) and the 0x008C92C0 test a
  static IsHitFromBehind model: all three are standalone executables that never link the row object or bind a table symbol, so the two deletes are
  witnessed by rebuild/src only (grep of rebuild/tests: no other file). A refresh to the new body can follow with the CCombatSequence OnCreate family.
- wsweep (logs/wsweep.txt): nothing missing (5 rows).
- Landing order: uBA before uBL (uBL carries a byte-identical copy of engine/CCombatAction.h so it grades on HEAD alone; drop that copy when uBA lands
  first).
- vland prints `WARN STANDIN_LEAF` for 0x008C9670 (catalog name `` `scalar_deleting_destructor' ``), the same manifest name the landed ??_G rows 0x008CC410 /
  0x008CA9A0 carry; no relabel.
- No HAND_TABLE_CHANGES, no derived `??_E` slot line, no DESCRIPTIVE_NAMES, no R522-7 in-place rename (all four are ports), no T3 line retired.
