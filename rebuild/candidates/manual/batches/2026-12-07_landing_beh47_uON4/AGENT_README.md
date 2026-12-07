# runs/uON4 (agent BEH47, 2026-12-07): the last eleven nf303 OnCreate rows; retires the 0x008B0650-family stand-in lines -- READY (lands AFTER uON1 and uON2)

11 rows, ACCEPT 11/11 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS); re-graded after a comment-only Identity edit. Self unchanged on every row.
Grades on HEAD alone; **lands after uON1 and uON2** (its two shared deletes retire lines whose other emitters are uON1 / uON2 rows).

| address | self | action ctor called (PDB reference form) | grade |
|---|---|---|---|
| 0x009062A0 | ?OnCreate@CCombatSequence_BanditAttackSide@@UAEXXZ | MidAttackSide 0x008B8200 (Ego_r + FableWin; new `_CTOR` in the `_PROTOTYPE` class) | RELOCATION_MATCH PASS |
| 0x00906630 | ?OnCreate@CCombatSequence_BanditAttackFar@@UAEXXZ | InterruptableFarAttack 0x00906B40 (FableWin, one PDB; new `_CTOR`) | RELOCATION_MATCH PASS |
| 0x00907930 | ?OnCreate@CCombatSequence_TrollOpeningGroundPound@@UAEXXZ | TrollAngryGroundPound 0x00908000 (one PDB; new `_CTOR`); `WFNextHappen = 0` (+0x28) | RELOCATION_MATCH PASS |
| 0x00907AE0 / 0x00907B60 | ?OnCreate@CCombatSequence_TrollBurrowPursue(NoZone)@@UAEXXZ | TrollTunnel 0x00908160 (one PDB; new `_CTOR`) | RELOCATION_MATCH PASS x2 |
| 0x00907BE0 / 0x00907C70 | ?OnCreate@CCombatSequence_TrollRockPursue(NoZone)@@UAEXXZ | TrollPursue 0x00908340 (one PDB; new `_CTOR`) | RELOCATION_MATCH PASS x2 |
| 0x00907EC0 | ?OnCreate@CCombatSequence_TrollRockIdle@@UAEXXZ | TrollIdle 0x00908270 (one PDB; NEW hand-written header) | RELOCATION_MATCH PASS |
| 0x00909DA0 | ?OnCreate@CCombatSequenceWhisperAttack360@@UAEXXZ | MidAttack360 0x0090A700 (Ego_r + FableWin; NEW hand-written header) | RELOCATION_MATCH PASS |
| 0x0090A4C0 | ?OnCreate@CCombatSequenceUnblockableFacing@@UAEXXZ | MidAttackFacing 0x0090A690 (one PDB; new `_CTOR`) | RELOCATION_MATCH PASS |
| 0x00909140 | ?OnCreate@CCombatSequence_WillLightning@@UAEXXZ | CastWillLightningSpell 0x008BC8C0 `(creature, long, float)` (Ego_r + FableWin; new `_CTOR` in the `_MAZE` class) | RELOCATION_MATCH PASS |

- **The ctor rows are not respelt here.** Their landed selves stay the pointer form (0x008B8200, 0x00906B40, 0x00908000, 0x00908160, 0x00908340, 0x00908270,
  0x0090A700, 0x0090A690; 0x008BC8C0 is `...@@QAE@PAVCThingCreatureBase@@JJ@Z`, a parameter-type difference as well). Each is a port onto its action header
  (the header has no virtual model for MidAttackSide; TrollIdle / MidAttack360 had no header; 0x008BC8C0 is a 320-byte body), listed in NAME_FIXES.tsv as
  leads. The OnCreate callers now bind the PDB spelling, so each address moves split_unknown -> split_fixable (self vs PDB binder), as 0x0090A700 /
  0x0090A690 already were through 0x0096AE50 / 0x0090A340. 0x00907D00 (TrollRockAdvance, outside nf303) still emits the pointer-form TrollPursue ctor.
- **Headers** (`HEADERS/engine/`, add-only, hdrcheck2 53/53 `=same`, includer proof 26/26 SAME): a declaration-only `_CTOR` in CCreatureAction_MidAttackSide.h,
  _InterruptableFarAttack.h, _TrollAngryGroundPound.h, _TrollTunnel.h (both with a leading `public:` inside the block: the anchor slot is protected),
  _TrollPursue.h, _MidAttackFacing.h, _CastWillLightningSpell.h; and two **NEW hand-written headers**, CCreatureAction_TrollIdle.h (vftable 0x0128E79C, slot 11
  Clone 0x00908660) and CCreatureAction_MidAttack360.h (vftable 0x0128EFD4, slots 11 Clone 0x0090A810 / 12 Initialise 0x008B6690): the landing beh46 ruling 2
  form (RTTI base CCombatActionBase, overrides from labels_rtti_port, every other slot checked equal to the base vftable, sizeof 0x114 from retail
  `push 0x114`). RULINGS_NEEDED 1. None is in BRIEF_DEF38.md's set.
- **TABLE_CHANGES** (11): 7 replace (made-up `??0CCombatAction_<addr>` / pointer-form ctor binders -> the PDB reference forms, no line bound them yet), 2 delete
  (0x0090A700 / 0x0090A690 made-up binders; the PDB lines are bound) and the 2 nf303 shared deletes `?AddAction@CCombatSequenceBase_008b0650@@QAEXABUCCountedPointer@@@Z`
  / `?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ` (witness 0x009062A0): object census (uON3 evidence/census_head_standins.tsv) = exactly the 24 rows of
  uON1 (10) + uON2 (3) + this run (11).
- **HAND_TABLE_CHANGES** (1 rewitness): `?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z` (0x00905FD0) 0x009062A0 -> 0x00906050: 7 landed rows outside
  nf303 still emit it (census). Not an nf303 line.
- pk_all NEQ=0 on all 11; vtgate2 GATE2 OK 11/11; relocation symbols: new/delete and the PDB ctor spellings (bound by this run's replace lines, or already);
  wsweep: only the TABLE_CHANGES lines + the HAND rewitness MISS; land_check pre (no-claim) PASS.
- EXPECTED_MOVES (cumulative trksim, the step after uON1-uON3): 0x008B0650 and 0x008B0B10 split_fixable -> agree_pdb (the 0x008B0B10 move fires only here, once both AddAction lines are gone); 0x008B8200 / 0x008BC8C0 / 0x00906B40 / 0x00908000 / 0x00908160 / 0x00908270 /
  0x00908340 split_unknown -> split_fixable. All runs: $A/ALL_EXPECTED_MOVES.tsv (21 moves).
