# runs/uK3 (agent BEH44, 2026-12-07): CCombatSequence OnCreate pass, mixed out-of-line / inline action rows -- READY after uK2

| address | change | grade |
|---|---|---|
| 0x009064B0 | port + respell `?OnCreate@CCombatSequence_NonInterruptableBoxStrafe@@QAEXXZ` (made-up non-virtual) -> `..@@UAEXXZ` (Ego_r + FableWin; vftable slot 1): StrafeBackward / DiagonalStrafeBR / DiagonalStrafeBL out of line on NEW declaration-only `_CTOR` opt-ins, CombatIdle on the existing `_MAZE` inline ctor | RELOCATION_MATCH PASS strict, first attempt |
| 0x00909BA0 | port + respell `?OnCreate@CCombatSequenceWhisperAdvance@@QAEXXZ` -> `..@@UAEXXZ` (Ego_r + FableWin): StrafeBackward / StrafeForward `_CTOR`, InterruptableMidAttack `_INLINE_CTOR` (uK2's header) | RELOCATION_MATCH PASS strict, first attempt |
| 0x00908A20 | port + respell `?OnCreate@CCombatSequence_VillagerCombo@@QAEXXZ` -> `..@@UAEXXZ` (Ego_r + FableWin): two IMA inline + VillagerAttackKnockdown `_CTOR` (bool true) | RELOCATION_MATCH PASS strict, first attempt |
| 0x00908B50 | VillagerComboUnblockable OnCreate (self unchanged): as 0x00908A20 with false | RELOCATION_MATCH PASS strict, first attempt |

- TABLE_CHANGES: none (the three old QAE spellings are selves only, emitted by no other row: grep of rebuild/src and reloc_bindings). The out-of-line
  ctor calls bind the existing PDB-form lines (0x008BFD60 / 0x008BFCA0 / 0x008BFC40 / 0x008BFD00 selves; 0x0097CF90's reference-form line witnessed by 0x00908A20).
- Headers (none in BRIEF_DEF36.md's set): StrafeBackward.h, StrafeForward.h, DiagonalStrafeBR.h, DiagonalStrafeBL.h (each Ego_r + FableWin
  `??0..@@QAE@AAVCThingCreatureBase@@0@Z`), VillagerAttackKnockdown.h (Ego_r 0x009A2B60 + FableWin 0x02C75030 `..@@QAE@AAVCThingCreatureBase@@0_N@Z`):
  declaration-only `_CTOR` inside `_VIRTUAL_MODEL`, the following asserts pinned at their old lines; InterruptableMidAttack.h byte-identical to uK2's.
  hdrcheck2: all six CHANGED, every macro `=same`; includer proof 34 / 34 SAME.
- Gates: strict 4/4; pk_all NEQ=0 x4; vtgate2 GATE2 OK 4/4; relocs reviewed; wsweep nothing missing (2 + 2 witnessed); trksim2: 0x009064B0 /
  0x00908A20 / 0x00909BA0 rtti_identified -> agree_pdb (EXPECTED_MOVES.tsv); land_check pre (no-claim) PASS.
- Lead: 0x0097CF90's self is still the pointer form `??0CCreatureAction_VillagerAttackKnockdown@@QAE@PAVCThingCreatureBase@@PAVCThing@@_N@Z` while the
  reference form is bound by line (split); its port onto the new `_CTOR` is the next step (NAME_FIXES).
- newpay.py's literal pass-pattern assert trips on 0x00908A20 / 0x00908B50 (their HEAD tests print the registered line through a format string); new_payload.json is written before the assert and carries the registered pattern, which the grade matched (PASS).
