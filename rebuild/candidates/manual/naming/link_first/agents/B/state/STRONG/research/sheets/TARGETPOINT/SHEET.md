# TARGETPOINT: NPlayerTargeting::CTargetPoint: growth copy and assignment copy
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00806c00 (speed): `std::__uninitialized_copy<NPlayerTargeting::CTargetPoint>`
- 00806ea0 (speed): `std::__copy<NPlayerTargeting::CTargetPoint>` (const source range)
Sources: (1) _M_insert_overflow 008092d0 and operator= 008085c0 of vector<CTargetPoint>, landed under full names; CTargetPoint in engine/NPlayerTargeting.h (PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 00806c00: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00806ea0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 008092d0: DECLARATION ONLY: drop the bodies of __uninitialized_copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: this row only declares the element copy constructor (retail calls 00806ae0 once for the single element), so its copy calls it and the home has it inlined. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Order / land together
- HDR_RANGE names 008085c0 and changes its 00807980 body to a declaration; this sheet does not edit 008085c0.
## Settled: do not decide again
- Both present selfs use a const source; 00806c00 is reached from growth with T* (non-const), 00806ea0 from operator= with const T* (read from the callers).
- 00806ea0 is __copy (`ret 0Ch`), not fill.
- 00807980 (__uninitialized_copy with const source, home of HDR_RANGE) and 00806e10 (__copy with T*, called by 00804020) are other addresses with other names: do not merge.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
