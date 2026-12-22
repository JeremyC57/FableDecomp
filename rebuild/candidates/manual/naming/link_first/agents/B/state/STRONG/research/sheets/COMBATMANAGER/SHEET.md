# COMBATMANAGER
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names (both PDBs unless noted)
- 006f0e10 `CDefinitionManager::GetDef<CAttackPatternDef>(const CCharString&, ..)`, 006f0ef0 `GetDef<CCombatSequenceDef>(long, ..)`: FableWin only (one PDB); the element type is the one each caller uses. 006f42e0 is right at HEAD.
- 006ec4f0 `FillCombatSequenceList` private const with `std::vector<CCountedPointer<CCombatSequenceBase> >&`; 006ed270 `RegisterAttackedCombatant` private; 006eda80 `RegisterAttackingCombatant` private.

## Rows to edit (6)
- 006f0e10, 006f0ef0: sr/SR7/try/<addr>.cpp (explicit instantiation of the shared header body; strong -> pick-any).
- 006ec4f0, 006ed270: sr/SR7/recipes/<addr>.cpp.
- 006eda80 (claim), by hand in its local class CCombatManager:
  - RegisterAttackedCombatant and RegisterAttackingCombatant under `private:`;
  - `GetCombatSequences(CThingCreatureBase*, CThingCreatureBase*, CSequenceVector*)` -> private `void FillCombatSequenceList(CThingCreatureBase& attacker, CThingCreatureBase& attacked, std::vector<CCountedPointer<CCombatSequenceBase> >& sequences) const;` and the call `FillCombatSequenceList(attacker, attacked, info.AttackerInfo.CombatSequences);`
  - the member CombatSequences becomes that std::vector. The local CSequenceVector exists only for its destructor (__destroy_aux called, then free). First try the shared vector with the opt-ins the row already has (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL) and delete CSequenceVector and CRetailAllocator. If the bytes move, keep CSequenceVector and cast at the call: `reinterpret_cast<std::vector<..>&>(..)`.
- 006edc50 (claim): declare RegisterAttackedCombatant and RegisterAttackingCombatant private in its local class. Nothing else. No row outside binds these two as public (read in the symbol index).

## Settled
- comdat_cmp IDENTICAL (read): 006f0e10 in 006ed270; 006f0ef0 and 006f42e0 in 006ec4f0. No other landed row defines the two new names.
- About twenty AI rows bind 006edc50 right; its self does not change.
- Follow-ups, not here: 006e8c30 (self should be private with a const def pointer, PDB; no hold) and 006f1360 (`_M_find<CCharString>` template form). The recipes already call them by those names.

STATUS: READY TO TRY (compile 006eda80, 006edc50)
