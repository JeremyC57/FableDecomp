# HDR_MAPINDEX_2
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 0042d5b1 (size, 83 bytes): `public: NUISystem::CUIState & __thiscall std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState>>>::operator[](unsigned long const &)`. Sources: Ego_r/FableWin; 45 landed binders. Self right. self already right (size home). Speed rows cannot emit the size body: declaration only is the fix there
- 0053cc6a (size, 27 bytes): `void __fastcall std::__destroy_aux<std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, NUISystem::CUIState>>> *>(std::map<unsigned long, NUISystem::CUIState, std:...`. Sources: STLport form, callers only (no PDB); 2 landed binders. 
## Which copies need nothing
- Size rows carry the same shared body in the home's mode. Measured equal: see rows.tsv (`equal`), no edit. Measured different: the row ends in another mode or has another opt-in: declaration only.
## Rows: 17 at most to edit (11 certain, 6 only if the compare differs, 0 mode mismatch)
- certain: 00427f31 0042819a 0053cc6a 0053cd69 0053cda0 00555440 005556f0 005a9cbe 005aaf28 005ad571 005c90fc
- compare first, likely no edit: 00427216 005385ae 005392fc 0053a0a1 0053cd46 0058f9bc
- measured equal, NO edit: 00428494
- switches used: FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (stlport/fable_containers.h); FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY (stlport/fable_map.h). Define before the first include of that header.
- edited elsewhere: 0041e6d3 in PLACEMENT_2
- have a claim line, ask first: 0041e6d3 00427216 005a9cbe 005aaf28 005ad571 005c90fc
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

## Check against the present HEAD (SR26)
- 0053cc6a is a home of STLHOMES_1. Differing copies of 0042d5b1 no longer block the link (A, 13:37), so the declaration-only edits of this sheet are cleanup.
- 0041e6d3 changed since (B_GETSUBDEF_1 and A's NE3_NR6 kit): read it again before an edit.

STATUS: OPEN (nothing left that the link needs: 0053cc6a moved to STLHOMES_1, the other edits only remove copies)
CHECKED AT 5af3fec296
