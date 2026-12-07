# runs/uAC1 (agent BEH48, 2026-12-07): four pointer-form action ctors to their PDB reference forms -- READY (independent)

4 rows, ACCEPT 4/4 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS; the tests are standalone).

| address | was (pointer-form self) | now | name source | grade |
|---|---|---|---|---|
| 0x00906B40 | ??0CCreatureAction_InterruptableFarAttack@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_InterruptableFarAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z | FableWin (one PDB) 0x02B3EFB0 | RELOCATION_MATCH PASS |
| 0x00908270 | ??0CCreatureAction_TrollIdle@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_TrollIdle@@QAE@AAVCThingCreatureBase@@0@Z | FableWin (one PDB) 0x02B42F00 | RELOCATION_MATCH PASS |
| 0x0090A700 | ??0CCreatureAction_MidAttack360@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_MidAttack360@@QAE@AAVCThingCreatureBase@@0@Z | Ego_r 0x00930D90 + FableWin 0x02B440E0 | RELOCATION_MATCH PASS |
| 0x0090A690 | ??0CCreatureAction_MidAttackFacing@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_MidAttackFacing@@QAE@AAVCThingCreatureBase@@0@Z | FableWin (one PDB) 0x02B44E00 | RELOCATION_MATCH PASS |

- The BEH46 uOC 0x008BFBE0 form: the action header's VIRTUAL_MODEL + the declaration-only `_CTOR` uON4 added, defined out of line; the TU emits the
  class vtable (vtgate2 GATE2 OK 4/4, 81 slots, slot 0 `??_E` bytes EQ to the landed `??_G`).
- Headers (HEADERS/engine, comment-only: the `_CTOR` notes now say the row is ported): CCreatureAction_InterruptableFarAttack.h, _TrollIdle.h,
  _MidAttack360.h, _MidAttackFacing.h. hdrcheck2 4 CHANGED, every macro `=same`; includer proof 12/12 SAME.
- TABLE_CHANGES: none. Every caller already binds the PDB spelling (uON4 / earlier). Object census of every retail caller (callers.py +
  census.sh; evidence/census_callers.tsv, symbol names only): 0x00906630, 0x00907EC0, 0x00909DA0, 0x0090A340, 0x0090A400, 0x0090A4C0 and
  0x0096AE50 reference only the reference forms. No pointer-form line exists in reloc_bindings for these four addresses.
- T3_PULL (2): the nf285 standin_alias lines at 0x0090A700 / 0x0090A690 (their made-up binders were deleted in uON4; the ctor rows are now
  on the real class). land_check pre (no-claim) PASS with T3PORT="0090a700:nf285 0090a690:nf285".
- pk_all NEQ=0; relocation symbols: new/delete-free; the base ctor, GetSoundPair, CCharString and SetCombatAnimation (bound); the `??_7` vtable
  symbols are bound by these rows already (reloc_bindings witnesses).
- EXPECTED_MOVES: the 4 addresses split_fixable -> agree_pdb.
