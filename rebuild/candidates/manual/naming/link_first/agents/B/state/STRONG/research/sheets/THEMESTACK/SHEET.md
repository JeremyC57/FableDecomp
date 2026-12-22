# THEMESTACK: std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00889230 (speed): `std::__uninitialized_fill_n<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>`; name right at HEAD
- 00889300 (speed): `std::__uninitialized_copy<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>`
- 008893d0 (speed): `std::__copy_backward<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>`
- 008895f0 (speed): `std::fill<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>`; name right at HEAD
- 006b6710 (speed): `std::__uninitialized_copy<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>` (const source range)
Sources: (1) _M_insert_overflow 00889b20 (landed under its full name) and 00889da0, which calls 00889b20 and the four helpers (read)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 00889300: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008893d0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006b6710: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00889da0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 00889da0 -> 006b62b0: caller says `??0CEnvironmentThemePriorityStackEntry@N00889da0@@QAE@ABU01@@Z`, self is `??0CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAE@ABV01@@Z`
- 00889da0 -> 00889b20: caller says `?_M_insert_overflow@?$vector@UCEnvironmentThemePriorityStackEntry@N00889da0@@@N00889da0@@QAEXPAUCEnvironmentThemePriorityStackEntry@2@ABU32@ABU__false`, self is `?_M_insert_overflow@?$vector@VCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@V?$allocator@VCEnvironmentThemePriorityStackEntry@NEnvironment`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Copies measured at HEAD
- 006b6710: copy in 006b6e10 SAME (90 v 90 bytes)
## Order / land together
- After or with THEMEWEIGHT. 008893d0 and 008895f0 are also on the list of SR22, 00889b20 is bound here without an edit.
## Settled: do not decide again
- 006b6710 would take the name of 00889300 (T* source) as its self is written today. Its only binder 006b6840 calls it with const T* and std::__false_type: that is its right name, so the two addresses keep two names. Respell both in the same kit.
- 006b62b0 (element copy constructor) is right and called out of line.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
