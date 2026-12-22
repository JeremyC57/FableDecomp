# REGIONNODE_LOWERBOUND: CVectorMap<long, CCountedPointer<CRegionConnectionNode>>::LowerBound, both overloads

## Names
- 00827b60 ?LowerBound@?$CVectorMap@JV?$CCountedPointer@VCRegionConnectionNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCRegionConnectionNode@@@@@@@@QBEPBU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@ABJ@Z (right at HEAD). Both selves are right at HEAD (00827b60 const, 00827b00 non-const, both PDBs). The fault is in the three binders, which use the stand-in classes CRegionNodeMap / SRegionNodeEntry.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00828590 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REGIONNODE_LOWERBOUND/src/00828590.cpp): shared engine/CVectorMap.h; the const Find on the const member (no const_cast).
- 008286a0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REGIONNODE_LOWERBOUND/src/008286a0.cpp): shared engine/CVectorMap.h; it binds the non-const twin 00827b00.
- 00828360 (draft, NOT compiled: /opt/fable_lane/sr/sheets/REGIONNODE_LOWERBOUND/src/00828360.cpp): the local map takes the template name and pair (the row models all its containers itself); the body stays visible and noinline.

## Settled: do not decide again
- The visible noinline body in 008286a0 and 00828360 is needed for retail's register use. The shared header has one too; 00828590 had only a declaration.
- The two CVectorMap.h bodies count with `long`, the homes with `int`: if a copy is not comdat_cmp IDENTICAL, use FABLE_RETAIL_CVECTORMAP_LOWERBOUND_COUNT_FIRST / _CONST_LOWERBOUND_COUNT_FIRST.

## Read or inferred
- Read: the three binders, both homes, the header.

STATUS: READY TO TRY (compile the three binders; compare their LowerBound copies)
