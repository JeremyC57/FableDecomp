# Landing BEH48 (2026-12-07): nine pointer-form action ctors, 57 CCombatSequence `??_G` rows and the six InterruptableNearAttack declarers

Landing order uAC1, uAC2, uAC3, uAC4, uNA1, uNA2, uNA3, uSG1, uSG2, uSG3, uSG4, uSG5, uAC5 (80 rows).

| record | rows | kind |
|---|---|---|
| this (uAC1) | ctors 0x00906B40 / 0x00908270 / 0x0090A700 / 0x0090A690 from the pointer form to the PDB reference forms; T3 nf285 ×2 retired (R48-5) | port |
| `..._beh48_uAC2` | TrollTunnel ctor 0x00908160 on the new inline TrollWhackGroundBase ctors (`_INLINE_CTOR`); its slot rows 0x008C5FD0 Initialise, GetEffectName 0x00908090 / 0x009081D0; 2 delete | port |
| `..._beh48_uAC3` | TrollRockAdvance::OnCreate 0x00907D00 with the TrollPursue 0x00908340, WalkInto 0x00908400 and WalkOutOf 0x009083A0 ctors; new hand-written engine/CCreatureAction_WalkOutOf.h; 1 delete, 2 replace | port |
| `..._beh48_uAC4` | CastWillEnflameSpell ctors 0x008BB450 / 0x008BB500 (`_VM_CTORS`) | port |
| `..._beh48_uNA1` | 0x00909FD0 onto the shared headers; deletes the made-up GenericResponseToDrain binder at 0x008BFD60; T3 nf303 entry 152 retired | port |
| `..._beh48_uNA2` | InterruptableNearAttack declarers 0x00906BA0 / 0x0087C7C0 / 0x006F8610 / 0x009067B0 (`_CTOR` / `_DEFAULT_CTOR`) | port |
| `..._beh48_uNA3` | 0x006F5C10 StatRegisterClass, the sixth declarer (R48-4) | port |
| `..._beh48_uSG1` .. `uSG4` | 55 CCombatSequence `??_G` rows from made-up `?ScalarDeletingDestructor@<C>@@` selves to the PDB `??_G` names, on uDG's pattern (one `_INLINE_CTOR` per sequence class; FableWin or Ego_d carved, one PDB each) | port |
| `..._beh48_uSG5` | `??_G` 0x008B4860 / 0x008B3FB0 with their slot rows GetName 0x008B4820 and OnCreate 0x00906FE0; 1 delete | port |
| `..._beh48_uAC5` | MidAttackSide ctor 0x008B8200 (`_OVERRIDES`) | port |

## Rulings
1. **R48-1:** nf293's FAMILY UNIT line is re-keyed from 0x008B8200 (landed here in uAC5) to 0x008BC8C0 (CastWillLightningSpell), an open
   family member. The family stays open for:
   - 0x00908000 + 0x008C63A0 (TrollAngryGroundPound);
   - 0x008BC8C0;
   - the sequence `??_G` rows 0x008B4AE0 / 0x008B4B60 / 0x008B53D0, after their slot selves.
2. **R48-2, accepted:**
   - The hand-written engine/CCreatureAction_WalkOutOf.h, on landing beh46 ruling 2's form (FableWin only, no members beyond the PDB base,
     Clone slot 11, sizeof 0x114 from retail operator new).
   - The inline TrollWhackGroundBase ctors: retail has no out-of-line copy and expands them in all three derived ctors (R1: the way retail
     does it).
3. **R48-3, allowed for BEH49:** the CCreatureAction `??_G` leads, whose retail ctors are out of line, may use a row helper that does
   `new C(source)` through the implicit copy ctor FableWin lists. This emits the vftable and the `??_G` without inventing an inline ctor
   retail does not have. Each row must still byte-match with pk clean.
4. **R48-4, accepted on "no new failure versus HEAD" (R37-2 terms):** uNA3's object has one NEQ pick-any copy
   (`_Rb_global<bool>::_M_decrement`), and HEAD's object has the same one. vtgate2 reads the same 31 BAD prototype vftables as HEAD (the
   TU's 70-slot base model). Both stay listed debt.
5. **R48-5, confirmed:** uAC1 retires both nf285 standin_alias lines. Their made-up binders were deleted by landing beh47 (uON4), and this run
   ports the ctor rows onto the real class.

land_check has no T3PORT switch. The coordinator therefore retired the three pulled T3 lines and re-keyed nf293 before `pre`.

## Coordinator checks
Every header change is add-only. The removed lines are `FABLE_STATIC_ASSERT` lines re-pinned with `FABLE_STATIC_ASSERT_AT` at their old line.
uNA2 and uNA3 carry byte-identical copies of CCreatureAction_InterruptableNearAttack.h. land_check pre PASS x13; land 80 rows, 0 held.
pk 0 NEQ, except ruling 4's debt line. Witness OK on all 13.

Derived slot lines: 431. slotscreen skipped 149 CONFLICT lines (134 from uNA3's base model; `DERIVED_skipped_conflict.txt`) and the
`??_E` lines. Of the 286 kept, 11 would make five CCreatureActionBase / CCombatActionBase base-slot symbols multi-target. Those are
derived-class overrides the headers do not declare, so they were skipped and queued (`DERIVED_skipped_multitarget.tsv`). The other 275
were applied (`DERIVED_TABLE_CHANGES_applied.tsv`) with no new multi-target symbol.

Tracker: exactly the 74 expected moves before and after the derived lines (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 62 rtti_identified to agree_pdb;
- 10 split_fixable to agree_pdb;
- 2 agree_unverified to agree_pdb.

agree_pdb is now 33,905.

## Open (`PRIORITY beh49`)
- nf293's rest (ruling 1).
- The twelve CCreatureAction `??_G` leads (ruling 3).
- 0x009080B0 TrollProjectileAttack with 0x009079C0.
- 0x008BB6F0.
- 0x00525CD0.
- The 11 base-slot derived lines.
- 0x00693B30 / 0x00693C70.
- 0x008CCD70 + 0x008CCC10.
- 0x00C26240.
- 0x009624D0 / 0x0096FCD0 / 0x0096FF10.
- The public FinishAction callers.
- SetKiller + OnDie.
- The pool (57).
