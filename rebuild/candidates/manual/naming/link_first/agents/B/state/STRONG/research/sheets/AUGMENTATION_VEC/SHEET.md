# AUGMENTATION_VEC: vectors of particle vectors in CTCObjectAugmentations
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 0076bd70 (speed): `std::__destroy_aux<std::vector<ParticleAndEndPoints, std::allocator<ParticleAndEndPoints> >>`
- 0076bdd0 (speed): `std::__destroy_aux<std::vector<AttackParticleAndEndPoints, std::allocator<AttackParticleAndEndPoints> >>`
Sources: (1) the landed destructor 007676a0 and _M_insert_overflow 0076c470 / 0076c590 call both homes by these names; engine/CTCObjectAugmentations.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 0076bd70: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0076bdd0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 007674a0: respell DestroyAux<T>(T*, T*, const FalseType&) to std::__destroy_aux and the two vectors to their full names with allocator; the operator= calls get the names of 0076b1e0 and 0076b320
- 007677e0: DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copies are 35 v 83 and 59 v 91 bytes (measured). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Copies measured at HEAD
- 0076bd70: copy in 007676a0 SAME (83 v 83 bytes)
- 0076bd70: copy in 007677e0 DIFFERENT (35 v 83 bytes)
- 0076bdd0: copy in 007676a0 SAME (91 v 91 bytes)
- 0076bdd0: copy in 007677e0 DIFFERENT (59 v 91 bytes)
## Held, or also named in another sheet
- 007674a0; also in sheets RANGE_1:follow
- 007677e0; HELD: claim B 2026-12-22: B_GETSUBDEF_1: differing copy of home 0x0042B248; handed ove; also in sheets PLACEMENT_2:definer TREE_ITER_NE:definer
## Order / land together
- 0076b320 changes in RANGE_1 (only its __copy).
## Settled: do not decide again
- 007676a0 emits equal copies (measured).
- 00768210 calls both under the right names; held by A, no edit needed.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
