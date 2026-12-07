# runs/uNA2 (agent BEH48, 2026-12-07): four InterruptableNearAttack local declarers onto the hand-written header -- READY (independent; header byte-identical to uNA3's)

4 rows, ACCEPT 4/4 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS). Every self is unchanged; these are
ports onto engine/CCreatureAction_InterruptableNearAttack.h (landing beh46 ruling 2).

| address | self (unchanged) | form | grade |
|---|---|---|---|
| 0x00906BA0 | ??0CCreatureAction_InterruptableNearAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (FableWin, one PDB) | the out-of-line COMDAT copy, defined on `_VIRTUAL_MODEL` + the new declaration-only `_CTOR` (the BEH45 LeapBack 0x00906A80 form) | RELOCATION_MATCH PASS |
| 0x0087C7C0 | ?Initialise@CCreatureAction_InterruptableNearAttack@@UAEXXZ (Ego_r + FableWin) | `_VIRTUAL_MODEL`; HEAD had no Leaf line | RELOCATION_MATCH PASS |
| 0x006F8610 | ?Clone@CCreatureAction_InterruptableNearAttack@@UBEPAVCCreatureActionBase@@XZ (Ego_r + FableWin) | `_VIRTUAL_MODEL` replaces the local class (same override set) | RELOCATION_MATCH PASS |
| 0x009067B0 | ?OnCreate@CCombatSequence_BanditAttackNear@@UAEXXZ (Ego_r + FableWin) | the uOC2 0x00908C80 form: InterruptableNearAttack `_INLINE_CTOR` + LeapBack `_INLINE_CTOR`, CCombatAction local, PushAction; HEAD's Leaf was the bare prefix | RELOCATION_MATCH PASS |

- Header (HEADERS/engine/CCreatureAction_InterruptableNearAttack.h, add-only):
  - `_CTOR`: declaration only. It is not for use with `_INLINE_CTOR`.
  - `_DEFAULT_CTOR`: inline `: CCombatActionBase(150) { }`, FableWin ??0CCreatureAction_InterruptableNearAttack@@QAE@XZ (one PDB). Used by uNA3.
  - The moved assert is pinned (AT 24). This copy is byte-identical to uNA3's (cmp).
  - hdrcheck2: CHANGED, default and every macro `=same`; includer proof 2/2 SAME.
- vtgate2 GATE2 OK 4/4 (vftable 0x01262D94, 81 slots; 0x009067B0 also emits LeapBack's 0x01263024); pk_all NEQ=0; TABLE_CHANGES none (wsweep: nothing
  missing; 0x009067B0 no longer emits the made-up ?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z, whose witness is 00906050). land_check pre (no-claim) PASS.
- EXPECTED_MOVES: none (no self changes).
- With uNA1 (0x00909FD0) and uNA3 (0x006F5C10), all six declarers named by landing beh46 ruling 2 are on the header.
