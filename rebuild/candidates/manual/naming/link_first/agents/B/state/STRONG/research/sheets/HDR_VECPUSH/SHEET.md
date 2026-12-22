# HDR_VECPUSH
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 004d18e0 (speed, 92 bytes): `public: void __thiscall CArray<std::pair<float, CSubtitledMessage::CCameraTag>>::push_back(std::pair<float, CSubtitledMessage::CCameraTag> const &)`. Sources: Ego_r/FableWin; 2 landed binders. claimed; recipe exists. PDB name is CArray<pair<float, CSubtitledMessage::CCameraTag> >::push_back; one binder uses the vector form: respell it
- 00ae83d0 (speed, 187 bytes): `public: void __thiscall CArray<C3DGroup2>::push_back(C3DGroup2 const &)`. Sources: Ego_r/FableWin; 3 landed binders. 
- 00411b90 (speed, 323 bytes): `public: std::vector<CActionInputControl, std::allocator<CActionInputControl>> & __thiscall std::vector<CActionInputControl, std::allocator<CActionInputControl>>::operator=(std::vector<CActionInputControl, std::allocator<CAction...`. Sources: Ego_r/FableWin; 3 landed binders. vector<CActionInputControl>::operator=; the home models the element as SCameraTagEntry. Keep the binders on FABLE_RETAIL_STLP_VECTOR_C (004085f0 is 569 v 557 bytes without it, its own comment); FABLE_RETAIL_STLP_VECTOR_ASSIGN matches there too
- 0040e350 (speed, 72 bytes): `CDateAndTime * __fastcall std::__copy<CDateAndTime *, CDateAndTime *, int>(CDateAndTime *, CDateAndTime *, CDateAndTime *, std::random_access_iterator_tag const &, int *)`. Sources: STLport form, callers only (no PDB); 3 landed binders. std::__copy<CDateAndTime*>: folded or shared body with CActionInputControl; three callers use the CDateAndTime form
## Rows: 13 at most to edit (7 certain, 6 only if the compare differs, 0 mode mismatch)
- certain: 0040e350 00411b90 004ce1b0 004d18e0 004d1eb0 0059aeaf 00ae83d0
- compare first, likely no edit: 004085f0 00408820 004091c0 00411b00 004cdc40 00ae3920
- switches used: FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 004ce1b0 004d18e0 004d1eb0
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 4 homes and the edited binders)
