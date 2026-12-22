# HDR_VECRESIZE
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00475e92 (size, 62 bytes): `public: void __thiscall std::vector<C2DVector, std::allocator<C2DVector>>::resize(unsigned int, C2DVector const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00476123 (size, 75 bytes): `public: void __thiscall std::vector<CQuickAccessItemButtonGuiDef, std::allocator<CQuickAccessItemButtonGuiDef>>::resize(unsigned int, CQuickAccessItemButtonGuiDef const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00477dea (size, 76 bytes): `public: void __thiscall std::vector<CEngineLocalDetailObjectDef, std::allocator<CEngineLocalDetailObjectDef>>::resize(unsigned int, CEngineLocalDetailObjectDef const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00478be4 (size, 73 bytes): `public: void __thiscall std::vector<CAbilityTrackLevelDef, std::allocator<CAbilityTrackLevelDef>>::resize(unsigned int, CAbilityTrackLevelDef const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 004ed07d (size, 73 bytes): `public: void __thiscall std::vector<CShopItemDef, std::allocator<CShopItemDef>>::resize(unsigned int, CShopItemDef const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 004eda6c (size, 75 bytes): `public: void __thiscall std::vector<CPrizeScoreDef, std::allocator<CPrizeScoreDef>>::resize(unsigned int, CPrizeScoreDef const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 004f9d32 (size, 73 bytes): `public: void __thiscall std::vector<CCardPositionsDef, std::allocator<CCardPositionsDef>>::resize(unsigned int, CCardPositionsDef const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00a97a50 (speed, 85 bytes): `public: void __thiscall std::vector<C3DTriangle2, std::allocator<C3DTriangle2>>::resize(unsigned int, C3DTriangle2 const &)`. Sources: STLport form, callers only (no PDB); 2 landed binders. 
- 0051be20 (speed, 147 bytes): `public: void __thiscall std::vector<CMapInfo, std::allocator<CMapInfo>>::resize(unsigned int)`. Sources: Ego_r/FableWin; 2 landed binders. 
- 00b2ec80 (speed, 93 bytes): `public: __thiscall std::vector<CGraphicFrame, std::allocator<CGraphicFrame>>::vector<CGraphicFrame, std::allocator<CGraphicFrame>>(unsigned int)`. Sources: FableWin; 1 landed binders. 
## Rows: 25 at most to edit (14 certain, 11 only if the compare differs, 0 mode mismatch)
- certain: 00475e92 00476123 00477dea 00478be4 004ed07d 004eda6c 004f9d32 005022f0 00502460 00506f30 0051be20 00a97a50 00abd280 00b2ec80
- compare first, likely no edit: 00475dfa 00476024 00477cd2 00478ae5 004ed04d 004eda32 004f9c07 00507650 00507c30 00a90900 00b2d330
- measured equal, NO edit: 00ae3c30
- switches used: FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE (stlport/fable_containers.h); FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL (stlport/fable_containers.h); FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY (stlport/fable_containers.h). Define before the first include of that header.
- also named in a kit or older sheet: 00476024 (VECTOR_ASSIGN_DEFS), 00476123 (VECTOR_ASSIGN_DEFS)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 10 homes and the edited binders)
