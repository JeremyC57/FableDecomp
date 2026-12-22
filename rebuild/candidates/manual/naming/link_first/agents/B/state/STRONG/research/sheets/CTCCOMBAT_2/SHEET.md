# CTCCOMBAT_2

## Names
- 00737f80 / 00737ff0 CDefinitionManager::GetDef<CMeleeCombatAbilityDef>(long / const CCharString&): FableWin.pdb (one PDB, a tracker note is enough); callers fill CTCCombat::AbilityList and PBlockCounterAbility / PFlourish360Ability.
- 00738810 std::__find, 00738720 std::remove_copy, 00738c20 std::__destroy_aux over CDefPointer<const CMeleeCombatAbilityDef>*: STLport 4.6 + the std::remove / erase call in 007366c0.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 00737f80: new self, explicit instantiation, strong -> pick-any
- 00737ff0: new self, explicit instantiation, strong -> pick-any
- 00738810: new self, explicit instantiation, strong -> pick-any
- 00738720: new self, pick-any; needed because 007366c0 no longer binds the old spelling
- 00738c20: new self, pick-any; as 00738720. SHARED with MELEEABIL: exactly one kit edits it, the one that lands first. See the decision below
- 007366c0: ported to the shared CTCCombat.h; binds the five homes right
- 007355f0: takes the body of CTCCombat::OnCreate and the opt-ins it needs (owner unit)
- 007363a0: becomes a thin row: Leaf line + #include of the landed 007355f0 source. recipes/007363a0.cpp holds the full unit text only because it was graded that way

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none

## Settled, do not decide again
- Parents first: CTCCOMBAT_1 must have LANDED.
- 00738c20: MELEEABIL (B5; also 00737190 00736590 00739bc0) does not wait for a parent, so MELEEABIL edits it and CTCCOMBAT_2 only checks that 007366c0's copy is IDENTICAL. If CTCCOMBAT_2 lands first, it edits 00738c20 and MELEEABIL drops it. Same name and same kind of source (explicit instantiation) in SR4 and SR14. Agreed with B5; B5 warns that MELEEABIL may land second, because landed 00736640 has a differing copy in the group of 00739bc0.
- 007363a0 newly emits ??_GCCombatAbilityData (31 v 29 bytes, unreferenced; 007355f0 emits it today): one `pick-any debt` line.
- 007355f0 loses its two differing ~CDefPointer<CDefClassBase> / Release copies here (opt-in ..._RELEASE_SIZE_BODY).

STATUS: WAITS for CTCCOMBAT_1, then READY (all eight graded MATCH / RELOCATION_MATCH; the unit graded at both 007355f0 and 007363a0; full definer check of the unit, gate and behaviour tests not run)
