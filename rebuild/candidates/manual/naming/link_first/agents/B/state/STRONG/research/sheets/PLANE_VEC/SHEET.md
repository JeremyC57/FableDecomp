# PLANE_VEC: std::vector<CPlane> growth copy
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00a11210 (speed): `std::__uninitialized_copy<CPlane>`
Sources: (1) reserve 00a13650, _M_insert_overflow 00a13720 and _M_fill_insert 00aab570 of vector<CPlane>, landed under full names; engine/CPlane.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (2 rows; details in rows.tsv, spellings old -> new per row there)
- 00a11210: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a13650: DECLARATION ONLY: drop the bodies of __uninitialized_copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copy is 62 v 56 bytes (measured), the element copy constructor of its model differs. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Copies measured at HEAD
- 00a11210: copy in 00a12ee0 SAME (56 v 56 bytes)
- 00a11210: copy in 00a13650 DIFFERENT (62 v 56 bytes)
## Settled: do not decide again
- The equal copy in 00a12ee0 (56 bytes, measured) shows the element form: FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32 gives CPlane a user copy constructor (Normal, Distance).
- 00a13720 and 00aab570 are not measured: compare first, declaration only if different.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
