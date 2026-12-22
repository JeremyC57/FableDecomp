# HDR_LISTDISPATCH
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 005152c0 (speed, 84 bytes): `public: void __thiscall std::list<C2DLineF, std::allocator<C2DLineF>>::_M_insert_dispatch<std::_List_iterator<C2DLineF, std::_Const_traits<C2DLineF>>>(std::_List_iterator<C2DLineF, std::_Nonconst_traits<C2DLineF>>, std::_List_i...`. Sources: STLport form, callers only (no PDB); 24 landed binders. Self right. self already right. Only copies in OWN and unmeasured rows are open: compare first, the two measured copies are equal
## Rows: 19 at most to edit (6 certain, 13 only if the compare differs, 0 mode mismatch)
- certain: 00509a20 005199e0 0051a880 00a84270 00a85050 00a852b0
- compare first, likely no edit: 00a7a8d0 00a825d0 00a826d0 00a82960 00a82b10 00a82be0 00a830a0 00a831d0 00a83570 00a83680 00a84470 00a848c0 00a84a60
- switches used: FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33 (stlport/fable_containers.h). Define before the first include of that header.
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the edited rows; no home changes)
