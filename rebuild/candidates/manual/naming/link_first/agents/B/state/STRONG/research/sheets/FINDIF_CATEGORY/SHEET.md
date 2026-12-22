# FINDIF_CATEGORY: std::find_if<CCategory*, CIsInventoryCategory>

## Names
- 005c08d3 ??$find_if@PAVCCategory@NInventory@@VCIsInventoryCategory@2@@std@@YIPAVCCategory@NInventory@@PAV12@0VCIsInventoryCategory@2@@Z (right at HEAD). Sources: STLport 4.6, FableWin predicate class, four landed binders (005bdfb1 005bf32d 005bf3c6 005bf4a3). Self right.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 005bf414 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDIF_CATEGORY/src/005bf414.cpp): the local CCategory and FindCategory go; engine/CCategory.h and the declared std::find_if, as landed 005bf3c6. CThing and the owner stay local (a full header port differs, 103 v 110 bytes, by the row's own note).
- 005bf654 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDIF_CATEGORY/src/005bf654.cpp): port onto the shared headers on the model of its landed sibling 005bf32d; the sink bodies go.

## Settled: do not decide again
- The predicate is one long pushed by value, so the call bytes equal the present FindCategory(first, last, long).
- 005bf654 fallback if the port does not match: keep the old text, replace FindCategory and its sink by the declared std::find_if with a one-member NInventory::CIsInventoryCategory.
- If GetPBaseDef().. in the header returns a value (it does: CDefPointer by value), the add-ref / release pair around GetSubDef in retail 005bf662..005bf689 is that temporary.

## Read or inferred
- Read: retail bytes of 005bf654, both sources, headers.
- Inferred: GetTC forms (const and non-const LowerBound: retail calls 0040f020 for the owner, 004365b0 for the item).

STATUS: READY TO TRY (compile 005bf414 and 005bf654)
