# HDR_OVERFLOW_2
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 009e1750 (speed, 243 bytes): `protected: void __thiscall std::vector<CQuickDrawTriInfo, std::allocator<CQuickDrawTriInfo>>::_M_insert_overflow(CQuickDrawTriInfo *, CQuickDrawTriInfo const &, std::__false_type const &, unsigned int, bool)`. Sources: STLport form, callers only (no PDB); 6 landed binders. 
- 00a82380 (speed, 252 bytes): `protected: void __thiscall std::vector<std::pair<unsigned __int64, bool>, std::allocator<std::pair<unsigned __int64, bool>>>::_M_insert_overflow(std::pair<unsigned __int64, bool> *, std::pair<unsigned __int64, bool> const &, st...`. Sources: STLport form, callers only (no PDB); 3 landed binders. 
- 00af0fa0 (speed, 218 bytes): `protected: void __thiscall std::vector<CCountedPointer<NParticleEngine::CParticleSystem>, std::allocator<CCountedPointer<NParticleEngine::CParticleSystem>>>::_M_insert_overflow(CCountedPointer<NParticleEngine::CParticleSystem> ...`. Sources: STLport form, callers only (no PDB); 2 landed binders. 
- 00af0710 (speed, 11 bytes): `public: static void __fastcall CCountedPointer<NParticleEngine::CParticleSystem>::DeleteData(void *)`. Sources: FableWin; 2 landed binders. Self right. DeleteData of CCountedPointer<CParticleSystem> (self, two binders) and of <CGuiVarTransferBase> (one binder): equal bodies on one address. RULED (main): keep the self, leave 00aeef40 to the alias table
## Order
- 00aeef40, 00aef1f0, 00aefaa0 settle two names each (00af0fa0 and 00af0710): first.
## Rows: 16 at most to edit (6 certain, 10 only if the compare differs, 0 mode mismatch)
- certain: 009e1750 009e1870 00a82380 00a83770 00aeef40 00af0fa0
- compare first, likely no edit: 009db700 009db810 009dbae0 009dbd10 009dc030 009dc2c0 00a79930 00a79a30 00aef1f0 00aefaa0
- switches used: FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (engine/CCountedPointer.h); FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY (stlport/fable_containers.h). Define before the first include of that header.
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 3 homes and the edited binders)
