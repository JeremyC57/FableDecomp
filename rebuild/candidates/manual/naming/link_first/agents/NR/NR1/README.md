# NR1: 154 rows that only had a lookalike PDB name (research finished 2026-12-21)
- `PROPOSALS.tsv`: 65 PROVEN, 2 DESCRIPTIVE, 87 GENERATE. `name_proposal_check.py` passes. The coordinator checked the 85 list comparators against the table slots
  in the retail exe, and that the PROVEN rows call the addresses their evidence cites.
- **No row rests on a lookalike alone**, so owner question Q7 has nothing left to decide for this list. 153 of the 154 lookalike leads were wrong.
- `NAME_FIXES.tsv`: 36 landed names to correct (28 are PDB spellings). None of the new names is held by another address.
- Editing: GEN5 takes the 87 GENERATE rows (GEN_PK1), plus 00870250, 00870230 and 0086f600 (kit 1) and 00993a30, 00993a10 (kit 2). The other PROVEN rows wait for an editor:
  53 CVectorMap Sort / Update members (edit together with the 17 landed Sort twins in NAME_FIXES), 5 std::distance, 3 OnItemSelected, 2 bool members, GFGetCycleCount.
- Not settled: 00827830 and 004ebace (type not fixed), 00cbdfd0 and 00cbe010 (likely map of unsigned __int64 to CCountedPointer<CActiveEntityScriptBase>),
  007bed30 (likely CTCShotDefinitionBase::SetKnockDown), 00c3a740 (same shape as the OneShotMailbox rows).
- `tools/`: vm2/vm3 pair every CVectorMap Sort / Update body by its sort callee; pk2/pk3 read a comparator's role from a libpk table; write.py `dist()` derives a
  `distance` name from its `__distance` callee. They read scratch pickles, so treat them as a reference, not as ready lane tools.
