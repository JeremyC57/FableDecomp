# HDR_UITREE
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 005b1a43 (size, 56 bytes): `private: std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, NUISystem::CList *>> * __thiscall std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISystem::CList *>, std::_Select1st<std::pair...`. Sources: STLport form, callers only (no PDB); 9 landed binders. 
- 005b1a8d (size, 56 bytes): `private: std::_Rb_tree_node<std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>> * __thiscall std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, std::pair<CWideString, long>>, std::...`. Sources: STLport form, callers only (no PDB); 11 landed binders. 
## Order
- All binders are size rows like the homes, so the shared body should give the home's bytes. Compare one copy (0059d0b8, 0059db82) with the new home first; if equal, no binder needs an edit and the sheet is the two homes only.
- Where a copy differs and the row has FABLE_RETAIL_STLP_TREE_MFIND_NOINLINE: keep it (the note at fable_map.h 556 says the visible body is needed for the leaf); use the per-row compare, not _MFIND_DECL.
- 005a04f7, 005ac10e (and 005a4cdd, 005a5b31, already done) hold a copy of 004115a0: in the same edit give 005a04f7 and 005ac10e FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY + FABLE_RETAIL_CBASICSTRING_COMPARE_BODY, size pragma below that include, as 005a4cdd does. 005ac10e also has FABLE_RETAIL_CBASICSTRING_CHAR_COMPARE_MINIMAP_PASS26: check it does not clash.
## Rows: 17 at most to edit (3 certain, 14 only if the compare differs, 0 mode mismatch)
- certain: 005aecc0 005b1a43 005b1a8d
- compare first, likely no edit: 0059d0b8 0059d1b1 0059d65a 0059d761 0059db82 0059e6bd 0059fafe 005a04f7 005a3734 005a4cdd 005a5b31 005a8175 005ac10e 005af64e
- switches used: FABLE_RETAIL_STLP_TREE_MFIND_DECL (stlport/fable_map.h). Define before the first include of that header.
- have a claim line, ask first: 005a04f7
- also named in a kit or older sheet: 005af64e (tattoo)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 2 homes and the edited binders)
