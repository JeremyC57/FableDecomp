# UNINIT_1: seven element types whose callers already bind the right names; only the helper rows are respelt
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00440180 (speed): `std::uninitialized_fill_n<CEnginePrimitiveHandle>`
- 00673c60 (speed): `std::__uninitialized_copy<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>>` (const source range)
- 00673ca0 (speed): `std::__uninitialized_copy<std::pair<long, CRandomAppearanceMorph::CSkeletalMorph>>` (const source range)
- 00673cf0 (speed): `std::__uninitialized_copy<std::pair<EExpressionType, CExpressionSet::CEntry>>` (const source range)
- 007dc500 (speed): `std::__uninitialized_copy<std::vector<CCard*, std::allocator<CCard*> >>`
- 007dc580 (speed): `std::__uninitialized_fill_n<std::vector<CCard*, std::allocator<CCard*> >>`
- 00cd25e8 (size): `std::__uninitialized_copy<CScriptGameResourceObjectScriptedThingBase>`
- 00cd2613 (size): `std::__uninitialized_fill_n<CScriptGameResourceObjectScriptedThingBase>`
- 00cd2afd (size): `std::fill<CScriptGameResourceObjectScriptedThingBase>`
- 00cd2e65 (size): `std::__uninitialized_copy<CScreenFilterSThingByPass>`
- 00cd2e90 (size): `std::__uninitialized_fill_n<CScreenFilterSThingByPass>`
- 00f37ad0 (speed): `std::__uninitialized_fill_n<CGPUScratchBufferTextureManager::CResourceEntry>`
- 00f37d30 (speed): `std::__copy_backward_ptrs<CGPUScratchBufferTextureManager::CResourceEntry>`
- 00673f90 (speed): `std::vector::_M_allocate_and_copy<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>>`
- 00674030 (speed): `std::vector::_M_allocate_and_copy<std::pair<EExpressionType, CExpressionSet::CEntry>>`
Sources: (1) the vector members that call them, landed under full names: 00442350, 006741e0, 00674300, 00674400, 007dc9a0, 00cd36df, 00cd378d, 00cd3dcd, 00f37f60, 00f381f0; element types from the PDB records of CRandomAppearanceMorph, CExpressionSet, CCard, CGPUScratchBufferTextureManager
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (16 rows; details in rows.tsv, spellings old -> new per row there)
- 00440180: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00673c60: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00673ca0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00673cf0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 007dc500: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 007dc580: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cd25e8: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cd2613: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cd2afd: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cd2e65: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cd2e90: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00f37ad0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00f37d30: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00673f90: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00674030: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cd26d7: frame-pointer wrapper (`ret 4`, passes a false-tag temporary to 00cd2613, read): it is STLport uninitialized_fill_n of the same element, size mode with frame pointer. Explicit instantiation with FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE + FABLE_STLP_OUTOFLINE_UNINIT_FILL_N under `optimize("y", off)` and `optimize("s", on)`, landed example 0040f5b0. No landed row calls it. If it does not match, only respell its callee
## Copies measured at HEAD
- 00673c60: copy in 0086d090 SAME (53 v 53 bytes)
- 00673c60: copy in 0086d530 SAME (53 v 53 bytes)
## Order / land together
- 00f37d30 wants FABLE_RETAIL_THEME_FILL_HELPERS_PASS30 (out-of-line __copy_backward_ptrs), 00a97040 is the landed example. No other sheet edits these rows.
## Settled: do not decide again
- 006741e0 also calls 00672eb0 (`__copy<const pair<unsigned long, CTextureMorph>*, ...>`) by the right name while that row has a stand-in self: account A holds it; tell A the name, nothing to edit here.
- The callers keep their own STLport text (same body as the shared header, read); do not port them in this kit.
- 00673c60 and 00673cf0 have equal bytes; 006741e0 (CTextureMorph) calls the first, 00674400 (CExpressionSet::CEntry) the second (read from the calls).
- 00cd25e8 / 00cd2613 / 00cd2e65 / 00cd2e90 / 00cd2afd are size-mode; their callers 00cd36df, 00cd378d, 00cd3dcd are size-mode too. The element copy constructors (00905330, and the one of CScreenFilterSThingByPass) are called out of line in retail, so they must be only declared in the draft: if the class header has the implicit constructor visible and VC7.1 inlines it, keep the row-local declared constructor of the caller 00cd36df / 00cd3dcd.
- If a class header changes the copy code of a home, use the element model of its caller row verbatim (its copy is the measured one) instead of inventing one.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
