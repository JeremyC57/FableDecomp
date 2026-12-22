# VECOVF_PTR: vector<T*>::_M_insert_overflow, 8 pointer elements
Nothing was compiled. 9 binder rows edited; the 8 homes are right (selfs read, protected IAE, `__true_type`), no home edit.
| home | element | binder |
|---|---|---|
| 00A5F8E0 | CStreamingFontDataBankEntry* | 00A5F430 |
| 00A62740 | CShaderBankEntry* | 00A623D0 |
| 00A639E0 | CFontDataBankEntry* | 00A636C0 |
| 00B29470 | CEngineLayerRenderer* | 00B262C0 |
| 00B3ABC0 | CEngineCamera* | 00B3A110 |
| 00B49ED0 | CEngineLightingManager::CManagerShadowedSpotLight* | 00B480E0 |
| 00B59F60 | CLocalDetailObjectCollectionType* | 00B59C70 |
| 00BDFC00 | const CLocalDetailObjectCollectionType* | 00BDEDD0, 00BDEF40 |
Sources: the home selfs (landed names from the caller's PDB member type) and the binder's own member; the binders' stand-ins differ only because their vector is local.
## Recipe (every binder row)
1. Remove the local vector / array template, the `#pragma auto_inline(off)` growth stub, its helper extern, the tag struct and the placement new.
2. `#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE`, include stlport/fable_containers.h (engine/CArray.h where the PDB member is a CArray) and give the member its real type. push_back then calls `_M_insert_overflow` with the shared name.
3. OUTOFLINE keeps the body visible and out of line: all these rows needed a visible body at HEAD (the empty tag shares an argument slot). The copy it emits is the STLport body, so it must be compared with the home. If the bytes hold with FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY, prefer that: no copy, nothing to compare.
## Decisions
- Start with 00A5F430, 00A623D0, 00A636C0 (three twins of one function), then 00BDEF40 and 00B262C0; 00B59C70 and 00BDEDD0 last (by-value push_back, and more vector members).
- The three NotifyEntryAdded rows keep their local bank classes (engine headers are opaque byte arrays there); only the vector becomes shared.
- 00765210 (CTCShapeManager*) is NOT here: its binder 00762090 is in sheet FIND_SHAPE with the static's rename.

STATUS: READY TO TRY (compile the 9 binders; compare the emitted copies with the 8 homes, 216 bytes each)
