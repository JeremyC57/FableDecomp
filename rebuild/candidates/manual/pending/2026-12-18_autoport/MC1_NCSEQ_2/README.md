# MC1_NCSEQ_2: the combat-sequence TU's two line-of-sight predicates

Missing-code kit (MC1, phase 2). Base: origin/FullDecomp e74232b6a8 (NCSEQ_1 landed as 116ad03dc2; the parent and CTCWeapon.h at HEAD are
byte-identical to what NCSEQ_1 shipped, FILES.tsv head_sha1 checked).

## Rows
| address | name | bytes | grade |
|---|---|---:|---|
| 0x009056F0 | NCombatSequenceIsValidModules::IsToFireRangedWeaponAtTarget | 721 | RELOCATION_MATCH, test PASS |
| 0x00905A20 | NCombatSequenceIsValidModules::IsTargetInLineOfSight | 516 | RELOCATION_MATCH, test PASS |
| 0x00905600 | `anonymous namespace'::GetPRangedWeaponFromCreature (owner, regraded) | 138 | RELOCATION_MATCH |

Both names are in Ego_r.pdb (0x0092C2C0 / 0x0092C5E0) and FableWin.pdb (0x02B3C600 / 0x02B3D490, combat_sequence_isvalid_predicates.obj,
the same object as the 0x00905600 helper), so they are proven. Both are new Option S thin rows on the landed parent
`rebuild/src/compiled/00/90/global_GetPRangedWeaponFromCreature_00905600.cpp`, which the kit replaces (OWNERS 00905600). The two bodies sit
between IsToLoadRangedWeapon and OnStartContinueAiming (Ego_r order).

## Shape
- The source follows FableWin's debug copies: the direction `target - creature`, the centre `(creature + target) / 2.0f` as a C3DVector, the
  radius `GetMagnitude2D() / 2.0f`, the IsNot(creature) / IsNot(target) / IsInFOV filters bound with GFFilter_Bind3 into the landed
  GetAllThingsInRoughArea instantiation 0x00905D10, then the camera manager's CTools::IsLineOfSight.
- 0x00905A20: the eye points are each position plus C3DVector(0, 0, 2.0f); the FOV is CombatFOV / 360.0f; the test is TEST_ALL.
- 0x009056F0: GetSubDef<CCombatAbilityUseProjectileWeaponDef>, a live loaded ranged weapon, then IsAimedForLongEnough(CombatAbility.SecondsDuration)
  or NCreatureAI::IsThingRunningAwayFromCombat(target). From / to are NThingShot::GetCreatureFirePosAndOrientation and GetCreatureFireAtPos.
  The FOV is 25.0f / 360.0f, and the test is 0x1F (TEST_ALL | TEST_PASSABILITY; no enumerator has that value). The two GetPos results of the
  centre are bound as references, target first. This gives retail's x87 operand order `fld [creature] ; fadd [target]`; the unbound
  expression loads target first.
- The opt-ins added to the parent are all existing ones; there is no header change. The three older rows grade unchanged.

## Gate (land_check.sh, logs/land_check.log)
- Regrade 5/5 with strict headers and strict leaf. Header policy: 0 gained warnings.
- pk_all: EQ 48, NEQ 0, NOADDR 261.
  - PK_DEBT.tsv excuses 6 copies: CDefPointer<CDefClassBase>::Release @ 0x00485033 and the matching destructor @ 0x0048550C, in each of the
    3 objects. These are unreferenced pick-any copies. comdat_cmp finds them object-identical to the copies of the landed emitter
    0x0097F3A0, which carries the same NEQ pair today.
- Link: 0 LNK2005 for the rows and for the owner. vtgate2: no vftable. Tracker: 0 moves (both rows already read agree_pdb).

## Landing
- Queue subject: `land: MC1_NCSEQ_2, the combat-sequence TU gets its two line-of-sight predicates IsToFireRangedWeaponAtTarget and IsTargetInLineOfSight, 2 rows (missing-code kit MC1_NCSEQ_2)`
- Body: `The landed GetPRangedWeaponFromCreature TU now also holds NCombatSequenceIsValidModules::IsToFireRangedWeaponAtTarget 0x009056F0 and IsTargetInLineOfSight 0x00905A20, rebuilt from their FableWin debug shapes on shared headers with existing opt-ins only, as two new Option S thin rows. Result: 2 new rows + the owner RELOCATION_MATCH, tests PASS, pk NEQ 0 (6 debt copies identical to landed 0x0097F3A0's), 0 tracker moves, 0 LNK2005.`
