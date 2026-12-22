# HDR_MAPINDEX_1
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 0042d5b1 (size, 83 bytes): `public: NUISystem::CUIState & __thiscall std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState>>>::operator[](unsigned long const &)`. Sources: Ego_r/FableWin; 45 landed binders. Self right. self already right (size home). Speed rows cannot emit the size body: declaration only is the fix there
## Which copies need nothing
- Speed rows cannot emit the 83-byte size body of 0042d5b1; the measured ones that differ prove it, one measured speed copy is equal (rows.tsv, `equal`). FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY is the edit; 00559a90 already has it (the index is older than the row: check only).
- The switch turns every map operator[] of the row into a declaration. rows.tsv names the other instances that leave with it; each must be a call in retail too.
## Rows: 15 at most to edit (6 certain, 0 only if the compare differs, 9 mode mismatch)
- certain: 00545b10 005518e0 00551bc0 00551ea0 005ff190 0060c900
- mode mismatch, edit: 00533d30 0053f1c0 005453d0 00546320 0054d170 00559a90 005e4be0 006001e0 00600b60
- measured equal, NO edit: 005fe840
- switches used: FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (stlport/fable_map.h). Define before the first include of that header.
- edited elsewhere: 00603000 in HDR_SEARCH
- have a claim line, ask first: 005518e0 00551bc0 005ff190 006001e0 00600b60 00603000 0060c900
- also named in a kit or older sheet: 005518e0 (B_STRONG_2), 00551bc0 (B_STRONG_2), 0060c900 (FIND_LONG mfind_string)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
- 1 further definers are measured DIFFERENT and are not in this sheet (compare.tsv): 0042d5b1>0060eeb0
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the edited rows; no home changes)
