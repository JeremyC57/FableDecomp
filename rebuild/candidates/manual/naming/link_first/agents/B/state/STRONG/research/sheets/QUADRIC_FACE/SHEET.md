# QUADRIC_FACE: std::vector<QuadricOptimiserInternals::COptimisedFace>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00ad1990 (speed): `std::__uninitialized_copy<QuadricOptimiserInternals::COptimisedFace>`; name right at HEAD
- 00ad1a00 (speed): `std::uninitialized_fill_n<QuadricOptimiserInternals::COptimisedFace>`
- 00ad04a0 (speed): `std::fill<QuadricOptimiserInternals::COptimisedFace>`; name right at HEAD
- 00ad19c0 (speed): `std::__copy_backward_ptrs<QuadricOptimiserInternals::COptimisedFace>`; name right at HEAD
Sources: (1) _M_insert_overflow 00ad4100 (landed under its full name) calls 00ad1990; 00ad54f0 calls 00ad4100 and all four helpers
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (1 rows; details in rows.tsv, spellings old -> new per row there)
- 00ad1a00: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00ad54f0: no edit here: ported in sheet VECOVF_MEMBERS
## Copies measured at HEAD
- 00ad1990: copy in 00acdb80 SAME (46 v 46 bytes)
## Held, or also named in another sheet
- 00ad54f0; also in sheets VECOVF_MEMBERS:caller
## Order / land together
- Land with VECOVF_MEMBERS (00ad54f0).
## Settled: do not decide again
- Only 00ad1a00 (uninitialized_fill_n) changes its name. 00acdb80 emits an equal copy of 00ad1990 (measured).
- 00ad54f0 calls 00ad19c0, which ends with `ret 8`: it is __copy_backward_ptrs(first, last, result, false tag), not __copy_backward. The port in VECOVF_MEMBERS lists FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE; it must use FABLE_RETAIL_THEME_FILL_HELPERS_PASS30 instead (00a97040 is the landed form), otherwise it calls a name that no row has.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
