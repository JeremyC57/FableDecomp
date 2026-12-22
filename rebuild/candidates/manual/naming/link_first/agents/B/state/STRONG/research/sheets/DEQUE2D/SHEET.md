# DEQUE2D: std::deque<C2DVector> iterator copies
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00a0e3d0: `??$__uninitialized_copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00ABU__false_type@0@@Z`; name right at HEAD
- 00a0e460: `??$__copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@H@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00ABUrandom_access_iterator_tag@0@PAH@Z`; name right at HEAD
- 00a0eb40: `??$copy@U?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@std@@U12@@std@@YI?AU?$_Deque_iterator@VC2DVector@@U?$_Nonconst_traits@VC2DVector@@@std@@@0@U10@00@Z`
Sources: (1) erase 00a0f040 and _M_insert_aux 00a0f4b0 of deque<C2DVector>, landed under full names, call 00a0eb40 and 00a0e680 by these spellings; 00a0ebc0 and 00a0ec80 call 00a0e3d0 by the right name
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (3 rows; details in rows.tsv, spellings old -> new per row there)
- 00a0eb40: respell in place: `_Deque_iterator<C2DVector, _Nonconst_traits<C2DVector> >` and `template <class _InputIter, class _OutputIter> _OutputIter __fastcall copy(_InputIter, _InputIter, _OutputIter)`; the made-up body of __copy_aux (it calls CopyAux_00a0e790) goes, leave a declaration of the full-iterator template
- 00a0e680: respell in place to the full iterator type and `template <class _InputIter, class _ForwardIter>`; element SElement8 becomes C2DVector; the made-up body of __uninitialized_copy (it calls UninitCopyLoop_00a0e3d0) goes, leave a declaration
- 00a0e790: respell in place to the full iterator type; the made-up body of __copy (it calls CopyRange_00a0e460) goes, leave a declaration
## Settled: do not decide again
- Today 00a0e680, 00a0e790 and 00a0eb40 each DEFINE a stub under the name of the function they call, which jumps to an invented helper. After the respell that stub would be a second, wrong definition of the home: it must be a declaration.
- The iterator needs a user copy constructor in the model (retail copies the four words in the caller, read in the sources).
- A declared __fastcall template with class arguments by value gives the same call: 30h bytes of arguments, hidden result in ecx.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
