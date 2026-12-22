# ANIMPAIR: std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >: helpers of the event vector
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 006fbae0 (speed): `std::__uninitialized_copy<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >>`
- 006fb830 (speed): `std::__copy_backward<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >>`
- 006fb8a0 (speed): `std::__destroy_aux<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >>`
- 006fbb30 (speed): `std::__uninitialized_fill_n<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >>`
- 006fbc50 (speed): `std::__copy<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >>`
Sources: (1) vector members 006fc2d0, 006fc6a0, 006fc7a0, 006fc950, 006fcf90 landed under the full pair name; the event vector is a member of NAnimationEvents::CManager (its Load 006fa4e0 and destructor 006fd330 reach the same helpers)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (12 rows; details in rows.tsv, spellings old -> new per row there)
- 006fbae0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006fb830: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006fb8a0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006fbb30: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006fbc50: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006fc6a0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 006fc2d0: (1) reserve copies from T*, not const T*: the callee becomes __uninitialized_copy<T*, T*>; (2) DECLARATION ONLY: drop the bodies of __uninitialized_copy and __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy.
- 006fc7a0: DECLARATION ONLY: drop the bodies of __copy_backward in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Its other two helper copies are equal (measured).
- 006fc620: respell the element USEventListPair in the two callees (__destroy_aux and __copy) to std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >, tag std::__false_type; declared only. The own name of the row (CArray<USEventListPair>) is a stand-in too, see below
- 006fd0b0: respell `DestroyRange(USEventListPair*, ...)` to std::__destroy_aux of the real pair, declared only; the other two callees (_M_range_insert 006fc950, reserve 006fc2d0) to their vector names
- 006fd330: respell the global-namespace __destroy_aux / __false_type / pair to std::
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 006fcd90
## Copies measured at HEAD
- 006fbae0: copy in 006fc7a0 SAME (67 v 67 bytes)
- 006fbae0: copy in 006fc2d0 DIFFERENT (54 v 67 bytes)
- 006fb830: copy in 006fc7a0 DIFFERENT (75 v 101 bytes)
- 006fb8a0: copy in 006fc2d0 DIFFERENT (36 v 47 bytes)
## Held, or also named in another sheet
- 006fbb30; HELD: A_INFLIGHT
- 006fbc50; also in sheets HDR_RANGE:home
- 006fc620; also in sheets HDR_RANGE:binder
## Order / land together
- Land together with HDR_RANGE for 006fbc50 (that sheet has it as a home: one of the two does it, not both) SR20 has left 006fc6a0 to this sheet.
## Settled: do not decide again
- 006fa4e0, 006fc950, 006fcf90, 006fd400, 006fc3e0 are right already.
- 006fbc50 (`__copy`, T* source) also stands in HDR_RANGE as a home; 006fbb30 is respelt here because the port of 006fc6a0 needs it.
- 006fb5c0 (CSmallVector::Copy) is protected in the caller spelling and public in its self: not touched here.
- Names of 006fc620 and 006fd0b0 themselves (CArray<USEventListPair>): the right form is CArray of the real pair (006fa4e0 calls 006fd0b0 that way). Respell them in the kit that owns the CArray members, not needed for linking the homes.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
