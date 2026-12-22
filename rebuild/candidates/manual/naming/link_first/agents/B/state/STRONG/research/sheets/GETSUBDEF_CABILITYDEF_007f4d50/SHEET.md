# GETSUBDEF_CABILITYDEF_007f4d50
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 005936c2 `CDefClassBase::GetSubDef<CAbilityDef>` const: already its self at HEAD, unchanged (PDB spelling; five landed callers bind it).

## Row to edit (1)
- 007f4d50 CTCCarriedActionUseAbility::OnActionUse: take sr/SR8/recipes/007f4d50.cpp, keep the landed comment block. The change is the element type: the landed row passes `CDefPointer<CAbilityDef>*`, retail and the PDB have `CDefPointer<const CAbilityDef>*`. Self unchanged.

## Settled
- The size body opt-in for CAbilityDef used by the recipe is landed in the headers (read).
- Copy of 005936c2: comdat_cmp IDENTICAL (read). The landed copies in 00584b86 0058807d 00590f0b 005f1b10 00645292 00652fa4 are IDENTICAL too, so the home needs no change.
- One reloc_bindings line goes (tables.tsv). All other callee names are the targets' own selves.
- No shared row with another group.

STATUS: READY
