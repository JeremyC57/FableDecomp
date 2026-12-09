# Landing def71_nymph (2026-12-09, account A, agent DEF71)

One row: 0x0080F270 `CTCNymph::PickNewTargetPos`, parameter port. Its local list is now `std::vector<C3DVector>` and the call goes to
`NCreatureHiding::GetValidPositions` through engine/NCreatureHiding.h, so the last stand-in binding of 0x0074A5D0
(`?GetValidPositions@@YIXAAUCPositionVector@@...`, restored by the def70_ora2 correction) is deleted and T3 nf308 0x0074A5D0 is resolved.
Census before the delete: `CPositionVector` is named by this row only (and a comment in 0x0091D930). Self, header and tests unchanged.

Left open: the row stays on row-local class models (strict HEADER_POLICY as at HEAD); two same-TU stand-in callees (LookUpSubDef,
Lookup_CSpecialEffectsDef_GetEffectFromString) are inherited.
