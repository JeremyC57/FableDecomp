# QUADRIC_VERTEX: std::vector<QuadricOptimiserInternals::CUniqueVertex>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00ad62e0 (speed): `std::__uninitialized_fill_n<QuadricOptimiserInternals::CUniqueVertex>`; name right at HEAD
- 00ad6ae0 (speed): `std::__uninitialized_copy<QuadricOptimiserInternals::CUniqueVertex>`
Sources: (1) _M_insert_overflow 00ad7c70 (landed under its full name) calls both under these names; the landed siblings 00ad6360 and 00ad6b50 have the same class in their selfs
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (2 rows; details in rows.tsv, spellings old -> new per row there)
- 00ad62e0: name right at HEAD; port the body to the shared header only if the kit wants one body (draft in src/), else no edit
- 00ad6ae0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00ad7e80: no edit here: ported in sheet HDR_QUADRIC
## Copies measured at HEAD
- 00ad62e0: copy in 00acdb80 DIFFERENT (62 v 65 bytes)
- 00ad62e0: copy in 00ad7c70 SAME (65 v 65 bytes)
- 00ad6ae0: copy in 00acdb80 DIFFERENT (71 v 69 bytes)
- 00ad6ae0: copy in 00ad7c70 SAME (69 v 69 bytes)
## Held, or also named in another sheet
- 00ad7e80; also in sheets HDR_QUADRIC:home
## Order / land together
- Land AFTER or with HDR_QUADRIC (edits 00acdb80 and ports 00ad7e80); alone it would leave two unequal copies in 00acdb80.
## Settled: do not decide again
- 00ad7c70 emits equal copies of both (measured).
- 00acdb80 emits different copies (62 v 65 and 71 v 69 bytes, measured) under the same names. They come with its own copy of _M_fill_insert 00ad7e80, which HDR_QUADRIC turns into a declaration (inferred, the kit agent checks that both copies leave the object; if not, declare the two helpers as well).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: WAITS (for HDR_QUADRIC; then READY TO TRY)
