# COMBO
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 006d7080 `CAttackHistoryCombo::IsComboSuccess(const std::list<std::pair<EDamageAttribute,long> >&) const`: PDB name; the list type is that of CTCHeroExperience::AttackHistory, which its only caller passes (read). HEAD's selves use CAttackList and CRetailList, both invented.

## Rows to edit (2): one Option S unit
- Owner 006d7120 CTCHeroExperience::GetAttackVariationMultiplier: sr/SR12/recipes/006d7120.cpp, whole source.
- Thin row 006d7080: its landed comment block, the full Leaf line (rows.tsv), one include of the owner file.

## Settled
- The owner's only foreign strong body is 006d7080's own function, at HEAD and in the recipe (read). It is the thin row's own function, so no declaration kit first.
- All opt-ins are landed. No source or test includes either file (read).
- 006d8790 and 006d8830 bind 006d7120 right.
- Pick-any copies with a landed home in the recipe object: 0041c780 and 0041c7c0 (std::_List_iterator_base), both equal to retail. Run the 6b pre-check for the thin row; I did not read whether these two homes are pick-any (0041c7c0's source takes the address of the header's inline, so it should be: inferred).
- No shared row with another group.

STATUS: READY TO TRY (compile the thin row 006d7080)
