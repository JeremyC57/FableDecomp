# GETDEF_00513160
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 00513160 `CDefinitionManager::GetDef<CThingCreatureDef>(long, CDefPointer<const CThingCreatureDef>*) const`: PDB name (FableWin only, the exact spelling); fifteen landed rows bind it.

## Rows (B6's kit B_GETDEF_1, p9_b6/k21/NOTES.txt; do not build a second one)
- 00513160: explicit instantiation of the shared header body, strong -> pick-any.
- 00836260, 0089f4a0: SR7 recipes. 006cc6b0, 00894500: their own differing, called copies become equal (B6's sources in p9_b6/k21/src).

## Settled
- B6 reports all five RELOCATION_MATCH and all four copies IDENTICAL (read in NOTES.txt). My comparison of the SR7 objects of 00836260 and 0089f4a0 with the SR7 home object: IDENTICAL.
- 006cc6b0 is also in B_STRONG_2: build from its landed text.
- Not compared by me: the copies in 00502e90 00662880 006628e0 00662930 006af3f0 0074a190 0074af50 0074b2b0 0074dbb0 007fe040 00802b60 00835b90 008a9100. B6 names only 006cc6b0 and 00894500 as differing; the 6b pre-check must confirm the rest.
- Screen flag on 00836260: its strong, differing copy of 004acb50 is at HEAD already. It must stay byte for byte or go.
- Follow-ups from the recipes: 00487b80 is `CPlayer::SetPlayerCharacter`, 00487cf0 `CPlayer::SetControlledCreature` (both PDB); 00863260 has a stand-in on both sides.

STATUS: WAITS (B_GETDEF_1, builder B6, after B_STRONG_2 has landed)
