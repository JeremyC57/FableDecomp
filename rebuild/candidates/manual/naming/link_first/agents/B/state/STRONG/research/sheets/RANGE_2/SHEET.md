# RANGE_2: growth helpers of seven vectors whose _M_fill_insert callers already bind the right names
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 006b6560 (speed): `std::fill<CIDrawEnvironmentParams::CThemeChannel>`
- 0081a4f0 (speed): `std::__copy_backward_ptrs<std::pair<EHeroMorphType, CParticleMorphs::CEntry>>`
- 00a00460 (speed): `std::__copy_backward_ptrs<CGraphicInfo>`
- 00a32170 (speed): `std::__copy<C3DGeneratorObject>`
- 00a39460: `??$copy@PAU?$pair@KJ@std@@PAU12@@std@@YIPAU?$pair@KJ@0@PAU10@00@Z`
- 00af1b30 (speed): `std::__copy_backward<NParticleEngine::CParticleEmitterInfo>`
- 00af6e10 (speed): `std::__copy_backward<std::pair<NParticleEngine::EPSCType, NParticleEngine::CComponentInstance>>`
Sources: (1) _M_fill_insert 006b6b30, 0081cd00, 00a01290, 00af2010, 00af7570, erase 00a33510, insert 00af7730 and _M_range_insert 00a39610, all landed under full names
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (9 rows; details in rows.tsv, spellings old -> new per row there)
- 006b6560: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0081a4f0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a00460: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a32170: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a39460: respell in place: copy<std::pair<unsigned long, long>*, std::pair<unsigned long, long>*>, T* source instead of const T*; body and `ret 4` stay
- 00af1b30: no complete header for NParticleEngine::CParticleEmitterInfo: put the element model of its caller 00af2010 (same class name) in place of the stand-in ParticleEmitterInfo and instantiate the shared __copy_backward (FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD + FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE)
- 00af6e10: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006b6b30: DECLARATION ONLY: drop the bodies of fill in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copy is 42 v 40 bytes (measured). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00a2ec40: respell the callee CopyGeneratorObjects to std::__copy<C3DGeneratorObject*, C3DGeneratorObject*, int> with std::random_access_iterator_tag and int* distance (the row passes long*), declared only
## Copies measured at HEAD
- 006b6560: copy in 006b6b30 DIFFERENT (42 v 40 bytes)
## Held, or also named in another sheet
- 006b6b30; also in sheets BLENDTHEME:definer PLACEMENT_2:definer
## Order / land together
- 006b6b30 is named in BLENDTHEME and PLACEMENT_2 without an edit.
## Settled: do not decide again
- 00a39460: _M_range_insert is instantiated on pair*, not const pair*, so the source is T* (read from 00a39610).
- 00af6690 (CComponentInstance assignment), 006b6590, 006b5b80, 00819280 and 009fffc0 are called by the same rows under right names while their rows have stand-ins; the last four are held by A.
- The home 0081a4f0 names CExpressionSet::CEntry today: same bytes, wrong element; its only caller is the CParticleMorphs vector.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
