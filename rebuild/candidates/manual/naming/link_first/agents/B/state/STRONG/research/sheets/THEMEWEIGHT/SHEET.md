# THEMEWEIGHT: std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00885ca0 (speed): `std::__uninitialized_copy<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>`
- 00885dd0 (speed): `std::uninitialized_fill_n<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>`
- 00885e60 (speed): `std::__copy_backward<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>`
- 00885d90 (speed): `std::fill<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CThemeWeight>`
Sources: (1) _M_insert_overflow 00889010 (landed under its full name) calls 00885ca0; 008890f0 calls 00889010 and the four helpers, so it is _M_fill_insert of the same vector (read)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (6 rows; details in rows.tsv, spellings old -> new per row there)
- 00885ca0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00885dd0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00885e60: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00885d90: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008890f0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 00889440
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 008890f0 -> 00889010: caller says `?_M_insert_overflow@?$vector@UElement@N008890f0@@@N008890f0@@QAEXPAUElement@2@ABU32@ABU__false_type@2@I_N@Z`, self is `?_M_insert_overflow@?$vector@UCThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@UCThemeWeight@CEnvironmentThemePrior`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Held, or also named in another sheet
- 008890f0; also in sheets VECOVF_POD:follow
## Order / land together
- SR20 has left 008890f0 to this sheet; VECOVF_POD changes 00889010 from QAE to IAE (its own name): land with it, or bind the IAE name meanwhile.
## Settled: do not decide again
- CThemeWeight is a struct (U) in engine/CEnvironmentThemePriorityStackEntry.h and in the name of 00889010.
- The landed sibling 00885ce0 (__uninitialized_fill_n): compare its class key; one key everywhere.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
