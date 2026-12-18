# Kit MC1_NCOMBAT_1: 5 new rows, the stand-alone NCombatSequenceIsValidModules tests 0x00905500..0x009059D0 (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 5c853654f6 (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_NCOMBAT_1_GATES_PASS`. Nothing committed.

## What the kit does
- **5 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS.tsv, LABELS.tsv, SELF_SYMBOLS.tsv). These are the combat-sequence
  "is valid" modules, `__fastcall (const CThingCreatureBase& creature, const CThingCreatureBase& target)`. The landed
  CCombatSequenceBase::StatRegisterClass 0x008B08B0 stores each one into its module table: `mov dword ptr [esp+14h], imm32` at
  0x008B08EF / 0x008B095B / 0x008B097F / 0x008B09A3 / 0x008B09C7. That store is the only reference to each function.
- Every row is plain C++ on the shared `engine/CThingCreatureBase.h`, with CThingPhysical's GetHealthPercentage opt-in, the PeekTC of
  `engine/CThing.h` and `engine/CTCAISummon.h`. Result: **1 MATCH, 4 RELOCATION_MATCH**, tests PASS.
- Names: each spelling is in both the Ego_r.pdb and FableWin.pdb name sets. The tracker already reads them agree_pdb, so there are 0 moves.
  Ego_r's order (0x0092C020..) matches retail's.

| address | bytes | row |
|---|---:|---|
| 0x00905500 | 3 | IsTargetBlocking (false) |
| 0x00905510 | 26 | IsTargetHealthOver75Percent (target GetHealthPercentage > 0.75f) |
| 0x00905530 | 24 | IsMyHealthBelow30Percent (own GetHealthPercentage < 0.3f) |
| 0x009055E0 | 31 | IsBalverineAbleToLunge (NBalverineCombat::CanLungeThisFrame && !NCreatureMode::IsKnockedDown(target)) |
| 0x009059D0 | 75 | IsAbleToSummon (PeekTC TCI_AI_SUMMON, GetNumberCanSummon > 0) |

## Not in this kit (grouped TU, needs a ruling on the split)
- Three units call the anonymous-namespace helper GetPRangedWeaponFromCreature 0x00905600: 0x00905690 IsToLoadRangedWeapon (93 B, MC1),
  0x00905C30 NCombatSequenceOnStartModules::OnStartContinueAiming (81 B, MC1) and 0x009056F0 IsToFireRangedWeaponAtTarget (721 B, MC2-sized).
  The landed 0x00905600 is built with a stand-in caller `CallGetPRangedWeaponFromCreature`.
- The retail shape is one TU, so it needs an Option S unit that replaces the 0x00905600 source. That unit spans the MC1/MC2 split.

## Gate notes
- Tracker: 0 moves (EXPECTED_MOVES is the header only). Header policy: 0 gained warnings, 0 notes.
- pk_all: EQ 3, NEQ 0, NOADDR 9 (unreached pick-any inline copies, unbooked: `logs/NOHOME_gained.txt`).
- vtgate2: no row emits a vftable. Link: 0 LNK2005. GAPS.tsv adds nothing.

## Landing
- Queue subject: `land: MC1_NCOMBAT_1, five NCombatSequenceIsValidModules tests (0x00905500..0x009059D0) get manifest rows and byte-matching sources, 5 rows (missing-code kit MC1_NCOMBAT_1)`
- Body: `The landed CCombatSequenceBase::StatRegisterClass stores the five combat-sequence validity modules into its module table, but they had no manifest line. Each new row is plain C++ on engine/CThingCreatureBase.h under its Ego_r + FableWin spelling: 1 MATCH + 4 RELOCATION_MATCH, tests PASS, 0 tracker moves, 0 LNK2005.`
