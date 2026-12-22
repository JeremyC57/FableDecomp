# HDR_OVERFLOW_1
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00710980 (speed, 209 bytes): `protected: void __thiscall std::vector<short, std::allocator<short>>::_M_insert_overflow(short *, short const &, std::__true_type const &, unsigned int, bool)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00710f70 (speed, 259 bytes): `protected: void __thiscall std::vector<CTransitionBlendAlpha, std::allocator<CTransitionBlendAlpha>>::_M_insert_overflow(CTransitionBlendAlpha *, CTransitionBlendAlpha const &, std::__false_type const &, unsigned int, bool)`. Sources: STLport form, callers only (no PDB); 1 landed binders. Self right. 
- 004d1250 (speed, 259 bytes): `protected: void __thiscall std::vector<std::pair<float, EConversationAttitude>, std::allocator<std::pair<float, EConversationAttitude>>>::_M_insert_overflow(std::pair<float, EConversationAttitude> *, std::pair<float, EConversat...`. Sources: STLport form, callers only (no PDB); 1 landed binders. Self right. 
- 00493ff8 (size, 180 bytes): `protected: void __thiscall std::vector<CSubtitleRenderer::CEmbeddedGraphic, std::allocator<CSubtitleRenderer::CEmbeddedGraphic>>::_M_insert_overflow(CSubtitleRenderer::CEmbeddedGraphic *, CSubtitleRenderer::CEmbeddedGraphic con...`. Sources: STLport form, callers only (no PDB); 1 landed binders. size home; the self lacks the allocator argument and the bool of the overflow signature
- 006a3950 (speed, 282 bytes): `protected: void __thiscall std::vector<NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser, std::allocator<NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser>>::_M_insert_overflow(NScreenEffect::CSc...`. Sources: STLport form, callers only (no PDB); 2 landed binders. Self right. 
- 00749420 (speed, 270 bytes): `protected: void __thiscall std::vector<std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus>, std::allocator<std::pair<CIntelligentPointer<CThing const>, NStealth::CDangerStatus>>>::_M_insert_overflow(std::pair<...`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 0075f860 (speed, 283 bytes): `protected: void __thiscall std::vector<CTCCameraPointScriptedSpline::CKeyCamera, std::allocator<CTCCameraPointScriptedSpline::CKeyCamera>>::_M_insert_overflow(CTCCameraPointScriptedSpline::CKeyCamera *, CTCCameraPointScriptedSp...`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 008258d0 (speed, 216 bytes): `protected: void __thiscall std::vector<CThingPhysical const *, std::allocator<CThingPhysical const *>>::_M_insert_overflow(CThingPhysical const **, CThingPhysical const *const &, std::__true_type const &, unsigned int, bool)`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00916d50 (speed, 216 bytes): `protected: void __thiscall std::vector<CCharString const *, std::allocator<CCharString const *>>::_M_insert_overflow(CCharString const **, CCharString const *const &, std::__true_type const &, unsigned int, bool)`. Sources: STLport form, callers only (no PDB); 1 landed binders. Self right. 
- 00b3ea70 (speed, 232 bytes): `protected: void __thiscall std::vector<CTextureManagerPoolInfo, std::allocator<CTextureManagerPoolInfo>>::_M_insert_overflow(CTextureManagerPoolInfo *, CTextureManagerPoolInfo const &, std::__false_type const &, unsigned int, b...`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00a72cc0 (speed, 258 bytes): `protected: void __thiscall std::vector<std::pair<long, C3DMeshVolume>, std::allocator<std::pair<long, C3DMeshVolume>>>::_M_insert_overflow(std::pair<long, C3DMeshVolume> *, std::pair<long, C3DMeshVolume> const &, std::__false_t...`. Sources: STLport form, callers only (no PDB); 1 landed binders. Self right. 
## Order
- 0070d1a0 and 0070d2f0 settle two names each (00710980 and 00710f70): first. 00943cf0 also binds 0065f7b4 (HDR_DEFS): its edit is here, both names.
## Rows: 25 at most to edit (15 certain, 10 only if the compare differs, 0 mode mismatch)
- certain: 00493ff8 004d1e20 006a23e0 0070d2f0 00710980 00749420 00749620 0075f860 0075faa0 0075fae0 008258d0 00916ef0 00917130 00a734d0 00b3ea70
- compare first, likely no edit: 0049417d 004ce550 006a3c70 0070d1a0 0075e4c0 008266e0 008a9880 00943cf0 00a6d670 00b3cb30
- switches used: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 006a23e0 00b3cb30
- also named in a kit or older sheet: 006a23e0 (CARRY), 00749420 (DANGERSTATUS), 00749620 (DANGERSTATUS), 008a9880 (CARRY), 00a6d670 (VECOVF_HELD), 00b3cb30 (TEXTUREMANAGER_INIT VECOVF_POD)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 6 homes and the edited binders)
