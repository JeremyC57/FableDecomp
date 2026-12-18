# MC1_NCSEQ_1: the combat-sequence TU around GetPRangedWeaponFromCreature (Option S), 2 new rows plus the parent replaced

Missing-code kit (MC1, phase 2). Base commit 5c853654f6 (origin/FullDecomp). Nothing committed.

## What the kit does
- **Parent replaced in place** (FILES.tsv `replace` with the HEAD sha1; OWNERS.tsv): the landed 0x00905600
  `global_GetPRangedWeaponFromCreature_00905600.cpp`.
  - It used to build the anonymous-namespace helper with a stand-in caller, `CallGetPRangedWeaponFromCreature`. That symbol is in no
    table: no self_symbols, reloc_bindings or oracle line.
  - It now holds the helper and two of its real retail callers, and the stand-in is gone.
  - The file moves from local CThingCreatureBase / CTCWeapon / CTCCarrying stand-ins to the shared `engine/CThingCreatureBase.h`,
    `CTCCarrying.h` and `CTCWeapon.h`, with CThing.h's PDB-named `IS_THING_ALIVE`.
  - Its Leaf line now carries the full Ego_r spelling,
    `?GetPRangedWeaponFromCreature@?A0x3295c2ae@@YIPAVCThing@@ABVCThingCreatureBase@@@Z`. The old line was a prefix, which fails the
    strict-leaf regrade; the anonymous hash is matched as a wildcard.
  - The parent still grades RELOCATION_MATCH, and its landed test is unchanged.
- **2 new manifest functions**, as Option S thin rows (OPTION_S.tsv `thin parent`): each has its own `// Leaf:` and includes the parent's
  file. The landed CCombatSequenceBase::StatRegisterClass 0x008B08B0 stores both into its module table; that is the only reference.

| address | bytes | row | grade |
|---|---:|---|---|
| 0x00905690 | 93 | NCombatSequenceIsValidModules::IsToLoadRangedWeapon: a live ranged weapon that is not loaded (`!IsProjectileWeaponLoaded`) | RELOCATION_MATCH |
| 0x00905C30 | 81 | NCombatSequenceOnStartModules::OnStartContinueAiming: GetTC the weapon, then `SetAiming()` | RELOCATION_MATCH |

- Names: both spellings are in the Ego_r.pdb and FableWin.pdb name sets, and the tracker already reads them agree_pdb (0 moves).
- **Header edit** (`replace`, add-only, off by default): `engine/CTCWeapon.h` `FABLE_RETAIL_CTCWEAPON_SETAIMING` declares
  ?SetAiming@CTCWeapon@@QAEXXZ (Ego_r + FableWin, landed at 0x005DA4D0).
- **Id-form TC queries**: the rows call `PeekTC(TCI_x, &tc)` / `GetTC(TCI_x, &tc)`, which expand the same way.
  - The one-argument form left unreferenced pick-any copies, ??$PeekTC@$$CBVCTCCarrying@@ / $$CBVCTCWeapon@@ and ??$GetTC@VCTCWeapon@@.
    These differ from retail's own out-of-line copies at 0x0059422B / 0x005C155B / 0x005C1688: pk NEQ 7, gate stop.
  - The id-form instantiations have no retail copy (NOADDR).
  - The HEAD parent's two NEQ debt copies also disappear.

## Not in this kit (still MC1's, next kit)
- 0x009056F0 IsToFireRangedWeaponAtTarget (721 B) and 0x00905A20 IsTargetInLineOfSight (516 B) belong to the same TU. Both call 0x00905D10
  (a further TU-local helper). They will come as a follow-up kit that replaces the parent again.

## Gate notes
- Regrade 3/3 (2 rows + owner 0x00905600) with strict headers and strict leaf. Header equivalence: 103 includers, 1 differs, and it is the
  kit's parent.
- Header policy: 0 gained warnings, 0 notes. pk_all: EQ 21, NEQ 0, NOADDR 42 (unbooked: `logs/NOHOME_gained.txt`).
- Link: rows and owner both 0 LNK2005 (Option S: the row link drops the parent object). vtgate2: no vftable. Tracker: 0 moves.

## Landing
- Queue subject: `land: MC1_NCSEQ_1, the combat-sequence TU around GetPRangedWeaponFromCreature gets its real callers IsToLoadRangedWeapon and OnStartContinueAiming in place of the stand-in, 3 rows (missing-code kit MC1_NCSEQ_1)`
- Body: `The landed 0x00905600 source now holds the anonymous helper with two of its retail callers instead of a made-up stand-in caller, on the shared thing, carrying and weapon headers. The two callers are new Option S thin rows (0x00905690, 0x00905C30) that include it, with one add-only CTCWeapon::SetAiming declaration opt-in. Result: 3 RELOCATION_MATCH, tests PASS, 0 tracker moves, 0 LNK2005.`
