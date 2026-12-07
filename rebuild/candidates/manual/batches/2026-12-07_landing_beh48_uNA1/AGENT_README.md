# runs/uNA1 (agent BEH48, 2026-12-07): 0x00909FD0 onto the shared headers; retires the made-up GenericResponseToDrain binder at 0x008BFD60 (T3 nf303 entry 152) -- READY (independent)

1 row, ACCEPT 1/1 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered test PASS). Self unchanged:
?OnCreate@CCombatSequenceWhisperStrikeStrafeBack@@UAEXXZ (Ego_r + FableWin). HEAD's Leaf line was the bare prefix `OnCreate`; it is now the full symbol.

- The uOC2 0x00908C80 form. One CCombatAction local holds both actions: InterruptableNearAttack through its `_INLINE_CTOR` (engine header, landing
  beh46 ruling 2), then the out-of-line StrafeBackward ctor 0x008BFD60 in its PDB spelling ??0CCreatureAction_StrafeBackward@@QAE@AAVCThingCreatureBase@@0@Z
  (Ego_r + FableWin; bound, witness 00908f20). Headers: engine/CCombatSequenceWhisperStrikeStrafeBack.h `_VIRTUAL_MODEL`, CCombatSequenceBase
  `_ACCESSORS`, CCombatAction.h, CCreatureAction_StrafeBackward.h `_VIRTUAL_MODEL` + `_CTOR`. No header changes, so no HEADERS/.
- One of the six InterruptableNearAttack local declarers (landing beh46 ruling 2). Its row-local model of that class is gone.
- TABLE_CHANGES (1 delete): ??0CCombatAction_GenericResponseToDrain@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z -> 0x008BFD60. That spelling names a real
  class (whose ctor is 0x0066A690), in pointer form, at the wrong address, and it is in no PDB set. Object census of every retail caller of 0x008BFD60
  (evidence/census_callers_008bfd60.tsv): only 0x00909FD0 emitted it; 0x009064B0 / 0x00906D20 / 0x009076C0 / 0x00908F20 / 0x00909BA0 reference
  the PDB spelling. (0x00906C10 and 0x008CCD70 reference neither: 0x00906C10's landed row is a different function at a call-site boundary.)
- T3_PULL (1): `nf303 0x008BFD60 port (census)` (entry 152), retired by the delete. That line's key address is not a row of this run, so no T3PORT is needed.
- vtgate2 GATE2 OK (the inline ctor emits the InterruptableNearAttack vtable 0x01262D94, 81 slots); pk_all NEQ=0; wsweep nothing missing after the
  delete; land_check pre (no-claim) PASS.
- EXPECTED_MOVES: 0x008BFD60 split_fixable -> agree_pdb (the last split at 0x008BFD60).
