# HDR_MISC
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00516180 (speed, 114 bytes): `public: void __thiscall CAFile::ReadVar<int>(int &, CASuspendableProcess *)`. Sources: Ego_r/FableWin; 2 landed binders. Self right. 
- 004fab40 (speed, 157 bytes): `public: bool __thiscall C2DBoxI::Overlapping(C2DBoxI const &) const`. Sources: Ego_r/FableWin; 3 landed binders. 
- 00479449 (size, 29 bytes): `public: void __thiscall std::list<COpinionTransientOffset, std::allocator<COpinionTransientOffset>>::push_back(COpinionTransientOffset const &)`. Sources: FableWin; 2 landed binders. 
- 004cc220 (speed, 62 bytes): `public: __thiscall std::list<CTCBase *, std::allocator<CTCBase *>>::~list<CTCBase *, std::allocator<CTCBase *>>(void)`. Sources: FableWin; 1 landed binders. 
- 00c9ec20 (speed, 24 bytes): `int __fastcall `anonymous namespace'::ilog(unsigned int)`. Sources: STLport form, callers only (no PDB); 2 landed binders. static ilog() of the Ogg Vorbis mapping pack and unpack code (read: coupling_mag / coupling_ang in both callers). Both callers define it themselves under a file-local name, so the link never needs this row (inferred). RULED (main): no edit
## Rows: 10 at most to edit (7 certain, 3 only if the compare differs, 0 mode mismatch)
- certain: 00479369 00479449 004cc220 004fab40 006384b0 00682810 00a7af60
- compare first, likely no edit: 004ff150 00c9ed80 01229260
- switches used: FABLE_RETAIL_C2DBOXI_OVERLAPPING (engine/C2DBoxI.h); FABLE_RETAIL_CAFILE_READVAR_DECL (engine/CAFile.h); FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY (stlport/fable_containers.h); FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26 (stlport/fable_containers.h). Define before the first include of that header.
- edited elsewhere: 004fe630 in HDR_STRINGEQ
- also named in a kit or older sheet: 00479369 (LISTBASE_1), 00a7af60 (VECOVF_MEMBERS)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 3 homes and the edited binders)
NOTE (SR23, 2026-12-22): 004cc220 is now edited in TREE_ERASE_4 as ~_List_base<CTCBase*>, not ~list (proof: LISTDTOR/SHEET.md). Leave it and its binder line out of this kit. Everything else here stays.
