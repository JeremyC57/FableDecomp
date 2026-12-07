# runs/uAC3 (agent BEH48, 2026-12-07): CCombatSequence_TrollRockAdvance::OnCreate and the three action ctors it calls -- READY (independent; one unit)

4 rows, ACCEPT 4/4 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS).

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x00908340 | ??0CCreatureAction_TrollPursue@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_TrollPursue@@QAE@AAVCThingCreatureBase@@0@Z | FableWin (one PDB) 0x02B42220 | RELOCATION_MATCH PASS |
| 0x00908400 | ??0CCreatureAction_WalkInto@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_WalkInto@@QAE@AAVCThingCreatureBase@@0@Z | FableWin (one PDB) 0x02B428B0 | RELOCATION_MATCH PASS |
| 0x009083A0 | ??0CCreatureAction_WalkOutOf@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_WalkOutOf@@QAE@AAVCThingCreatureBase@@0@Z | FableWin (one PDB) 0x02B426D0 | RELOCATION_MATCH PASS |
| 0x00907D00 | ?OnCreate@CCombatSequence_TrollRockAdvance@@UAEXXZ (self unchanged; row-local models) | same, on the shared headers | Ego_r + FableWin | RELOCATION_MATCH PASS |

- One unit: 0x00907D00 is the only caller of the WalkInto / WalkOutOf ctors, and the last one still emitting the TrollPursue pointer form. Porting it
  alone would open two new splits, so the three ctors ride with it.
- 0x00907D00 takes the uON4 0x00907BE0 form: one CCombatAction local, `CreatureAction.Reset(new ...)`, PushAction three times, then the base OnCreate.
  It sits on CCombatSequence_TrollRockAdvance.h `_VIRTUAL_MODEL` (unchanged) and CCombatSequenceBase `_ACCESSORS`.
- Headers (HEADERS/engine, add-only):
  - CCreatureAction_WalkInto.h: new declaration-only `_CTOR` in the generated VIRTUAL_MODEL class; its moved assert is pinned (AT 29).
  - **NEW hand-written CCreatureAction_WalkOutOf.h** on the landing beh46 ruling 2 form (as uON4's TrollIdle.h). WalkOutOf is in FableWin only, with no
    Ego_r layout. Slot 11 Clone 0x009086F0 comes from labels_rtti_port; every other slot is checked equal to the CCombatActionBase vftable (slot 0
    apart). sizeof 0x114 comes from retail `push 0x114` in 0x00907D00, and the header adds no members. See RULINGS_NEEDED.
  - CCreatureAction_TrollPursue.h: comment only.
  - hdrcheck2: 2 CHANGED (every macro `=same`) + 1 NEW; includer proof 7/7 SAME (re-run after dropping an unchanged TrollRockAdvance.h copy).
- TABLE_CHANGES (3):
  - delete the TrollPursue pointer-form binder (witness 00907d00). The PDB form is bound by 00907be0.
  - replace the WalkInto / WalkOutOf pointer-form binders (witness 00907d00) with the PDB forms.
  - Object census of every retail caller (evidence/census_callers.tsv): 0x00907BE0 / 0x00907C70 already reference the reference form, and nothing
    else calls these ctors (callers.py). wsweep after the lines: nothing missing.
  - `?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z` (0x00905FD0) is no longer emitted by 0x00907D00. Its witness is 00906050, so no line change.
- vtgate2 GATE2 OK 4/4 (the ctor objects emit the three action vtables; slot 0 `??_E` bytes EQ); pk_all NEQ=0. land_check pre (no-claim) PASS.
- EXPECTED_MOVES: 0x00908340 split_fixable -> agree_pdb; 0x00908400 / 0x009083A0 agree_unverified -> agree_pdb.
- Leads (not in scope): the made-up `??_G` self of WalkOutOf 0x00908570 (`?CCreatureAction_WalkOutOf_scalar_deleting_destructor@@...`; Ego_d carved
  `??_GCCreatureAction_WalkOutOf@@UAEPAXI@Z`) and of WalkInto 0x00908590.
