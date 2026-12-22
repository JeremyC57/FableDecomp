# MINIMAPDATA: std::vector<CMinimapData> growth and std::vector<CMinimapData::MinimapTheme> assignment
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 0082cb70 (speed): `std::__uninitialized_copy<CMinimapData>`
- 0082c450 (speed): `std::vector::_M_allocate_and_copy<CMinimapData::MinimapTheme>`
Sources: (1) _M_insert_overflow 0082cd80 and operator= 0082c980, landed under full names; both classes in engine/CMinimapData.h (PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 0082cb70: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0082c450: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0082cd80: DECLARATION ONLY: drop the bodies of __uninitialized_copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: the element copy constructor is only declared in this row; the home has it inlined (203 bytes, read). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 0082c980: respell `vector::_M_allocate_and_copy(size, const T*, const T*)` as the protected member template `template <class _ForwardIterator> pointer _M_allocate_and_copy(size_type, _ForwardIterator, _ForwardIterator)`, declared only
## Settled: do not decide again
- The const source range in the present self of 0082cb70 is wrong: the only caller passes T*.
- _M_allocate_and_copy is a protected member template: 20 or more landed selfs have the ??$..IAE form, the shared header emits it.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
