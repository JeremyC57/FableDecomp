# HDR_SIZE_VECDTOR
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00594be8 (size, 35 bytes): `public: __thiscall std::vector<std::pair<long, CDefPointer<CContextSensitiveItemDef const>>, std::allocator<std::pair<long, CDefPointer<CContextSensitiveItemDef const>>>>::~vector<std::pair<long, CDefPointer<CContextSensitiveIt...`. Sources: FableWin; 1 landed binders. 
- 005bc080 (size, 35 bytes): `public: __thiscall std::vector<std::vector<std::pair<long, long>, std::allocator<std::pair<long, long>>>, std::allocator<std::vector<std::pair<long, long>, std::allocator<std::pair<long, long>>>>>::~vector<std::vector<std::pair...`. Sources: FableWin; 2 landed binders. 
- 005bbc4e (size, 69 bytes): `public: bool & __thiscall std::map<EClothingSuitPart, bool, std::less<EClothingSuitPart>, std::allocator<std::pair<EClothingSuitPart const, bool>>>::operator[](EClothingSuitPart const &)`. Sources: FableWin; 2 landed binders. 
- 005f9f14 (size, 35 bytes): `public: __thiscall std::vector<CDefPointer<CHeroAbilityDef const>, std::allocator<CDefPointer<CHeroAbilityDef const>>>::~vector<CDefPointer<CHeroAbilityDef const>, std::allocator<CDefPointer<CHeroAbilityDef const>>>(void)`. Sources: FableWin; 3 landed binders. 
- 005fa3a5 (size, 56 bytes): `public: void __thiscall std::vector<CDefPointer<CHeroAbilityDef const>, std::allocator<CDefPointer<CHeroAbilityDef const>>>::push_back(CDefPointer<CHeroAbilityDef const> const &)`. Sources: Ego_r/FableWin; 1 landed binders. 
## Order
- 005b76d1 and 005b8743 settle two names each (005bc080 and 005bbc4e): do them first.
- 00591b7f is released by A and is edited in ctxdef too (its last line `#pragma optimize("y", on)`): one kit, both edits. That line changes all its template copies, so compare ~vector 00594be8 again afterwards.
## Rows: 12 at most to edit (9 certain, 2 only if the compare differs, 1 mode mismatch)
- certain: 00591b7f 00594be8 005b76d1 005b8743 005bbc4e 005bc080 005f4c45 005f9f14 005fa3a5
- compare first, likely no edit: 005f4b30 0064db2b
- mode mismatch, edit: 005f64dd
- switches used: FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE (stlport/fable_containers.h); FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 00591b7f 005b76d1 005b8743
- also named in a kit or older sheet: 00591b7f (ATEXIT_4 ctxdef)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 5 homes and the edited binders)
