# HDR_QUADRIC
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00ad7e80 (speed, 320 bytes): `public: void __thiscall std::vector<QuadricOptimiserInternals::CUniqueVertex, std::allocator<QuadricOptimiserInternals::CUniqueVertex>>::_M_fill_insert(QuadricOptimiserInternals::CUniqueVertex *, unsigned int, QuadricOptimiserI...`. Sources: STLport form, callers only (no PDB); 2 landed binders. 
- 00ad6420 (speed, 115 bytes): `public: float & __thiscall std::map<unsigned long, float, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, float>>>::operator[](unsigned long const &)`. Sources: FableWin; 3 landed binders. 
- 00ad6740 (speed, 137 bytes): `public: CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction> & __thiscall std::map<std::pair<long, long>, CCountedPointer<QuadricOptimiserInternals::CVertexPairContraction>, std::less<std::pair<long, long>>, std::...`. Sources: FableWin; 1 landed binders. 
- 00514c10 (speed, 180 bytes): `public: std::pair<std::_Rb_tree_iterator<unsigned long, std::_Nonconst_traits<unsigned long>>, bool> __thiscall std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator...`. Sources: STLport form, callers only (no PDB); 11 landed binders. Self right. 
- 0042fe07 (size, 45 bytes): `private: void __thiscall std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long>>, std::less<unsigned long>, std::allocator<std::pair<unsigned lo...`. Sources: STLport form, callers only (no PDB); 5 landed binders. 
- 0086e5c0 (speed, 333 bytes): `public: void __thiscall std::vector<CRandomAppearanceMorph::CBodyPartMesh, std::allocator<CRandomAppearanceMorph::CBodyPartMesh>>::_M_fill_insert(CRandomAppearanceMorph::CBodyPartMesh *, unsigned int, CRandomAppearanceMorph::CB...`. Sources: STLport form, callers only (no PDB); 2 landed binders. claimed; recipe exists (p9_b4/k10 and SR3): use it, not a new port
## Order
- 00acdb80 (00ad7e80 and 00ad6420) and 00aca830 (00ad6740 and 00514c10) settle two names each: first. 0086e5c0 is independent.
## Rows: 17 at most to edit (13 certain, 1 only if the compare differs, 3 mode mismatch)
- certain: 0042fe07 00430046 006301a0 0086bfb0 0086e5c0 009c8990 00ac97d0 00aca0c0 00acdb80 00ad3940 00ad6420 00ad6740 00ad7e80
- compare first, likely no edit: 00aca830
- mode mismatch, edit: 004317d0 009cda70 00a8b990
- measured equal, NO edit: 00ac8360 00accbf0 00acdb80 00b2c010
- switches used: FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 0086e5c0
- also named in a kit or older sheet: 0086bfb0 (BODYPARTMESH), 0086e5c0 (BODYPARTMESH), 00acdb80 (VECOVF_MEMBERS)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 5 homes and the edited binders)
NOTE (SR23, 2026-12-22): 0042fe07 and 00430046 are now edited in TREE_ERASE_4 under the same names. Leave them out of this kit. Everything else here stays.
