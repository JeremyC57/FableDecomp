# TESTQUEST
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 00624a30 `std::vector<CTestQuest>::operator=`: already its self, unchanged.

## Rows (B4 has the group: p9_b4/k10/rowsW2.txt; do not build a second one)
- 0061a9d0, 0061aa80, 0061ab30, 0061ac60, 0061ad60: sr/SR3/recipes/<addr>.cpp.
- 0061a8a0: new self `CTCInventoryQuests::GetTestQuestsToDisplay(std::vector<CTestQuest>&)` (PDB), strong -> pick-any in the same kit (ruling R1), since the five callers emit a copy.
- 004aa0d0 and 004adb50 belong to the group.

## Settled
- Copy of 00624a30 in all five recipe objects: IDENTICAL to the home at HEAD (read). The landed rows' present copies differ (329 v 345 bytes), so all five must move together.
- The callers also stop using stand-ins for 00414c90 (CTBaseSingleton<CConsole>::Get) and 004abd90 (std::__destroy_aux<CTestQuest*>); see rows.tsv.
- 005bce49 is `NInventory::CTCInventoryBase::DrawInventoryText` in the PDB; the recipes call it so, its self is still CTCInventoryBase_Retail. Follow-up, no claim.
- Same name, other group: B5's TESTQUEST (00623390, 00624760, home 00623e90) in B_STRONG_5's left list. Same element type, no shared row; order does not matter.

STATUS: WAITS (B_TESTQUEST_1, which holds 004a89d0 and 004adf40; then builder B4's kit)
