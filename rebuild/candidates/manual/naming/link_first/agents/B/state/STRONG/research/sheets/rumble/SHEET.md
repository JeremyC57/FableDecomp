# rumble
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Name
- 007f1ee0 `CDefClassBase::GetSubDef<CRumbleDef>` const: already its self at HEAD, unchanged. Sources: landed self (PDB spelling), landed caller 007f1930 binds it.

## Row to edit (1)
- 007f1b70 CTCDRumble::Create: take the recipe sr/SR9/recipes/007f1b70.cpp as the whole source, keep the landed comment block. It drops the invented namespace NFactory007f1b70 (its own CCharString, CThingBaseDef, CRumbleDef) for the shared headers. Self unchanged.

## Settled
- Every call of the recipe object goes to a name that is the target's own self (read). No new binding is needed; five old bindings lose their only binder (tables.tsv).
- Its copy of 007f1ee0 is comdat_cmp IDENTICAL to the home (read); landed 007f1930 also IDENTICAL.
- The seven other rows in rows.tsv bind 007f1b70 or 007f1ee0 right: nothing to do. A holds 0078fd60 and 00795300; the kit does not touch them.
- No shared row with another group.

STATUS: READY
