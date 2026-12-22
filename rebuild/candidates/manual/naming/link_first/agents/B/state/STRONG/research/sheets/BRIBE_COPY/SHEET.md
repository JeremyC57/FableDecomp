# BRIBE_COPY: copy of CCrimeWaitingForBribe into a deque
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 007b5400: `??$__copy@PBVCCrimeWaitingForBribe@@V?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@VCCrimeWaitingForBribe@@@std@@@std@@@std@@H@std@@YI?AV?$back_insert_iterator@V?$deque@VCCrimeWaitingForBribe@@V?$allocator@V`
Sources: (1) CTCGuard::OnSerialise 007b3760 calls the home by the full spelling; the class in engine/CCrimeWaitingForBribe.h
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 007b5400: respell in place: back_insert_iterator over std::deque<CCrimeWaitingForBribe, std::allocator<...> > (allocator argument added); body stays
- 007b5530: respell to std::__copy_aux of the same iterators (element SPair8 -> CCrimeWaitingForBribe) and its callee to the home name, declared only; distance int*, not long*
- 007b5560: respell to std::copy of the same iterators and its callee to the home name, declared only
## Order / land together
- 007b3760 also stands in sheet bribe, without an edit.
## Settled: do not decide again
- 007b5530 and 007b5560 have no landed caller; their names are read from their shape (false tag by reference, or no tag).
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
NOTE from main, 2026-12-22: one kit with HIDDENDUP_VEC, which holds 007b5530 and 007b5560.
