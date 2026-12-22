# TESTQUEST
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 00624a30 `std::vector<CTestQuest>::operator=`: already its self, unchanged.

## Rows (B4 has the group: p9_b4/k10/rowsW2.txt; do not build a second one)
- 0061a9d0, 0061aa80, 0061ab30, 0061ac60, 0061ad60: sr/SR3/recipes/<addr>.cpp.
- 0061a8a0: new self `CTCInventoryQuests::GetTestQuestsToDisplay(std::vector<CTestQuest>&)` (PDB), strong -> pick-any in the same kit (ruling R1), since the five callers emit a copy.
- 004aa0d0 (SR3/recipes/004aa0d0.cpp, matches): new self `std::__uninitialized_fill_n<CTestQuest*, unsigned int, CTestQuest>`; explicit instantiation, /Gr; strong -> pick-any (library template).
- 004adb50 (SR3/recipes/004adb50.cpp, matches): new self `std::vector<CTestQuest>::_M_insert_overflow(.., const __false_type&, ..)`, which landed 004adf40 and 004a0d90 already bind. Its strong stand-in of 004aa0d0 is the copy the trial link takes today (OPEN_2); the recipe emits the header body: compare it with 004aa0d0.
- These two may go first and alone: 0061a8a0 is the only binder of the old overflow name (`..@CTestQuestVector@@..`); its table line then points at the new self until 0061a8a0 is built.

## Settled
- Copy of 00624a30 in all five recipe objects: IDENTICAL to the home at HEAD (read). The landed rows' present copies differ (329 v 345 bytes), so all five must move together.
- The callers also stop using stand-ins for 00414c90 (CTBaseSingleton<CConsole>::Get) and 004abd90 (std::__destroy_aux<CTestQuest*>); see rows.tsv.
- 005bce49 is `NInventory::CTCInventoryBase::DrawInventoryText` in the PDB; the recipes call it so, its self is still CTCInventoryBase_Retail. Follow-up, no claim.
- Same name, other group: B5's TESTQUEST (00623390, 00624760, home 00623e90) in B_STRONG_5's left list. Same element type, no shared row; order does not matter.

STATUS: READY TO TRY (B_TESTQUEST_1 has landed: 004a89d0 and 004adf40 are ported at HEAD; seven recipes match, 0061a8a0 in the same kit as its five callers)
