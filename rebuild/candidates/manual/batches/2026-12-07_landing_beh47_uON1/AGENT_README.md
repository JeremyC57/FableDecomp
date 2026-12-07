# runs/uON1 (agent BEH47, 2026-12-07): ten nf303 OnCreate rows onto the shared CCombatSequence / action headers -- READY (lands FIRST; the landing order uON1, uON2, uON3, uON4, uGD, uLC2 is mandatory)

10 rows, ACCEPT 10/10 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS); re-graded after a comment-only Identity edit (Ego_r + FableWin). Grades on HEAD alone.
Landing beh46 ruling 1 (nf303): each row drops the row-local `CCombatSequenceBase_008b0650` / `CCountedPointer` / `CCombatAction_<addr>` models and
calls `?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z`, `?OnCreate@CCombatSequenceBase@@UAEXXZ` and the action ctor's PDB spelling (the
BEH46 uOC route, tools/gen_oc47.py). Self unchanged on every row. The action ctors these rows call are already landed in their PDB form.

| address | self | action ctor (PDB form, landed) | grade |
|---|---|---|---|
| 0x009076C0 | ?OnCreate@CCombatSequence_TrollRockShuffleBack@@UAEXXZ | StrafeBackward 0x008BFD60 (existing `_CTOR`) | RELOCATION_MATCH PASS |
| 0x00908FE0 | ?OnCreate@CCombatSequenceWhisperSortYourselfOut@@UAEXXZ | StrafeForward 0x008BFD00 (existing `_CTOR`) | RELOCATION_MATCH PASS |
| 0x009070E0 | ?OnCreate@CCombatSequence_FodderMainAttack@@UAEXXZ | FodderPrimaryAttack 0x00907320 (new `_CTOR`; FableWin, one PDB) | RELOCATION_MATCH PASS |
| 0x00907170 | ?OnCreate@CCombatSequence_FodderUnblockableMainAttack@@UAEXXZ | FodderUnblockablePrimaryAttack 0x009073A0 (new `_CTOR`; one PDB) | RELOCATION_MATCH PASS |
| 0x00907200 | ?OnCreate@CCombatSequence_FodderSecondaryAttack@@UAEXXZ | FodderSecondaryAttack 0x00907440 (new `_CTOR`; one PDB) | RELOCATION_MATCH PASS |
| 0x00907290 | ?OnCreate@CCombatSequence_FodderCombatIdle@@UAEXXZ | FodderIdle 0x009074C0 (new `_CTOR`; one PDB) | RELOCATION_MATCH PASS |
| 0x00908780 | ?OnCreate@CCombatSequence_VillagerAttack@@UAEXXZ | VillagerAttack 0x0097CF30 (new `_CTOR`; Ego_r + FableWin) | RELOCATION_MATCH PASS |
| 0x009088D0 | ?OnCreate@CCombatSequence_VillagerStepIn@@UAEXXZ | VillagerAdvance 0x0097CFF0 (new `_CTOR`; Ego_r + FableWin) | RELOCATION_MATCH PASS |
| 0x00908E90 | ?OnCreate@CCombatSequenceWhisperTooCloseLeapBack@@UAEXXZ | LeapLong 0x008B8190 (new `_CTOR`; Ego_r + FableWin) | RELOCATION_MATCH PASS |
| 0x00908E00 | ?OnCreate@CCombatSequenceWhisperLunge@@UAEXXZ | UnblockableMidAttack 0x008BFBE0 (existing `_CTOR`; ends 0x008BFBE0's split) | RELOCATION_MATCH PASS |

- **Headers** (`HEADERS/engine/`, add-only, a declaration-only `_CTOR` inside each VIRTUAL_MODEL class, the plain FABLE_STATIC_ASSERT after it pinned at its
  old line): CCreatureAction_FodderPrimaryAttack.h, _FodderUnblockablePrimaryAttack.h, _FodderSecondaryAttack.h, _FodderIdle.h, _VillagerAttack.h,
  _VillagerAdvance.h, _LeapLong.h. hdrcheck2: 7 CHANGED, default and every macro `=same` (49/49); includer proof 25/25 SAME. None is in BRIEF_DEF38.md's set.
- **TABLE_CHANGES** (8): 6 replace (the made-up `??0CCombatAction_<addr>@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z` binders -> the PDB spelling the ctor
  row already carries as its self; no line binds that spelling yet) and 2 delete (VillagerAdvance / UnblockableMidAttack: the PDB line is already bound,
  witnesses 0x00908960 / 0x00906380). Each made-up token is emitted only by its witness (source grep of `CCombatAction_<addr>` over rebuild/src/compiled).
  No line for 0x008BFD60 / 0x008BFD00: `CCombatAction_008bfd60` / `_008bfd00` stay emitted by 0x00906D20 / 0x00906DB0 (their witnesses, run uON2).
- The shared stand-in lines (`?AddAction@CCombatSequenceBase_008b0650@@...`, `?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ`,
  `?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z`) keep their witness 0x009062A0 (ported last, run uON4, where the AddAction / OnCreate lines are deleted and Reset is rewitnessed); no hand line here.
- pk_all NEQ=0 on all 10; vtgate2 GATE2 OK 10/10; relocation symbols logs/relocs.txt (new/delete, and the six replaced ctor spellings, NOBIND on HEAD,
  bound by this run's replace lines); wsweep: only the 8 TABLE_CHANGES lines MISS; land_check pre (no-claim) PASS.
- EXPECTED_MOVES (cumulative trksim, the step from HEAD to HEAD + uON1): 8 ctor addresses split_fixable -> agree_pdb (0x008B8190, 0x008BFBE0, 0x00907320, 0x009073A0, 0x00907440, 0x009074C0,
  0x0097CF30, 0x0097CFF0).
- No T3 line retired; no DESCRIPTIVE_NAMES (every name PDB), no R522-7 (all ports), no NAME_FIXES.
