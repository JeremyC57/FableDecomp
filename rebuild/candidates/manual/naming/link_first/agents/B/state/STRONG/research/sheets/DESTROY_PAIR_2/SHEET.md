# DESTROY_PAIR_2: range destroy of four vectors, speed mode
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 009b8070 (speed): `std::__destroy_aux<std::pair<unsigned long, CDefinitionManager::CDefClassInfo>>`
- 00a37af0 (speed): `std::__destroy_aux<CClassTypeInfo>`
- 00a70ee0 (speed): `std::__destroy_aux<std::pair<CCharString, C3DMeshVolume>>`
- 00cdc000 (speed): `std::__destroy_aux<NScript::CQ_AmbushTradersScript::TeleportData>`
Sources: (1) _M_insert_overflow 009b8dd0, 00a37e20, 00a72dd0 and ~vector 00cdd0d0 of the four element types, landed under full names, call the homes by these spellings
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (6 rows; details in rows.tsv, spellings old -> new per row there)
- 009b8070: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a37af0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a70ee0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00cdc000: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 009b02e0: respell DestroyRange_CDefClassInfo to std::__destroy_aux<std::pair<unsigned long, CDefinitionManager::CDefClassInfo>*> with std::__false_type, declared only; the vector member holds the pair (18h bytes), not CDefClassInfo
- 00a37360: respell _Destroy_range(CClassTypeInfo*, CClassTypeInfo*, const SScalarTag&) to std::__destroy_aux<CClassTypeInfo*> with std::__false_type, declared only (a second edit beside the list change of LISTBASE_1)
## Held, or also named in another sheet
- 00a37360; also in sheets LISTBASE_1:caller
## Order / land together
- 00a37360 also changes in LISTBASE_1: best in one kit, else the second builder keeps the first change. 00a72dd0 stands in VECOVF_HELD (compare only here).
## Settled: do not decide again
- 00a6d550 declares an explicit specialisation, 00a37e20 and 00a380e0 declare only: no copy in these objects.
- 009b40f0, the other stand-in callee of 009b02e0, belongs to a tree family and stays.
- CCharString elements of the drafts need FABLE_RETAIL_CCHARSTRING (out-of-line destructor 0099eae0).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
