# UNINIT_2: CEngineTextureMorph uninitialized copy: a size-mode home with a speed-mode definer
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 005bbc93 (size): `std::__uninitialized_copy<CEngineTextureMorph>` (const source range); name right at HEAD
Sources: (1) copy constructor 005bbdf1 and operator= 00728830 of vector<CEngineTextureMorph> (both pass a const range)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (2 rows; details in rows.tsv, spellings old -> new per row there)
- 00707b10: respell the callee: the single-parameter template `__uninitialized_copy<T>` becomes `template <class _InputIter, class _ForwardIter> _ForwardIter __fastcall __uninitialized_copy(_InputIter, _InputIter, _ForwardIter, const __false_type&)`, declared only; the call passes const T* first and last
- 00728830: DECLARATION ONLY: drop the bodies of __uninitialized_copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Copies measured at HEAD
- 005bbc93: copy in 005b9641 SAME (43 v 43 bytes)
- 005bbc93: copy in 005bc1b0 SAME (43 v 43 bytes)
- 005bbc93: copy in 00728830 DIFFERENT (68 v 43 bytes)
## Held, or also named in another sheet
- 00707b10; also in sheets HDR_BLENDDESC:definer
## Order / land together
- Before or together with the "blend" group of SR13 (home 006cade0): 00728830 blocks that group too. 00707b10 is also named in HDR_BLENDDESC (as a definer without an edit there).
## Settled: do not decide again
- The home is right and stays: 43 bytes, size mode, calls the copy constructor 005bb9fa out of line.
- 00728830 is speed mode and has the element copy inlined (68 v 43 bytes, measured): a copy can never be equal, so only a declaration works.
- 005b9641 and 005bc1b0 emit equal copies (measured), 005bbdf1 only declares.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
