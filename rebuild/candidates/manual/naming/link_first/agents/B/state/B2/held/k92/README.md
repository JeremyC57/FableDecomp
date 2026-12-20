# B_OPTFACEVEC_1: vector<COptimisedFace>::_M_fill_insert 0x00AD54F0 and uninitialized_fill_n 0x00AD1A00 leave their row-local stand-ins for the shared STLport and QuadricOptimiser headers, so the whole COptimisedFace vector helper family is bound by one spelling each

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_OPTFACEVEC_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at __BASE__. Gated at __GATED__.
**REVIEW** (self respells of row-local stand-ins; one copy row gains one existing opt-in; no header edit, no flag change).

**Problem.** vector<QuadricOptimiserInternals::COptimisedFace>::_M_fill_insert 0x00AD54F0 was a row-local stand-in (namespace N00ad54f0,
`Element` of 72 raw bytes, local vector / helper templates) spelt `?_M_fill_insert@?$vector@UElement@N00ad54f0@@@N00ad54f0@@...`. Its five callees
0x00AD04A0 fill, 0x00AD1990 __uninitialized_copy, 0x00AD19C0 __copy_backward_ptrs, 0x00AD1A00 uninitialized_fill_n and 0x00AD4100 _M_insert_overflow
were therefore bound by N00ad54f0 spellings as well as their own (group 2 split_unknown), and 0x00AD54F0 was itself split (its callers
COptimisedPrimitive::COptimisedPrimitive 0x00ACDB80 and 0x00AD6860 bind the STLport spelling). 0x00AD1A00 was a generated stand-in
`?UninitFillN_CElement72_00ad0100_00ad1a00@@...`.

**Rows (3, all in band).**
- 0x00AD54F0 self respell -> `?_M_fill_insert@?$vector@VCOptimisedFace@QuadricOptimiserInternals@@V?$allocator@VCOptimisedFace@QuadricOptimiserInternals@@@std@@@std@@QAEXPAVCOptimisedFace@QuadricOptimiserInternals@@IABV34@@Z`
  (the spelling its two callers bind): explicit instantiation on stlport/fable_containers.h + engine/QuadricOptimiserTypes.h COptimisedFace (Ego_r.pdb,
  72 bytes) with the includes / opt-ins of the landed caller 0x00ACDB80, plus the headers' existing per-helper fastcall opt-ins
  (FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD, _PASS22_COPY_BACKWARD_FASTCALL, FABLE_RETAIL_THEME_FILL_HELPERS_PASS30, _STLP_FILL_FASTCALL,
  _STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26, _STLP_UNINITIALIZED_FILL_N_NOINLINE). RELOCATION_MATCH (as at HEAD), pk_all NEQ 0: its pick-any copies of all
  five callees and of the COptimisedFace copy ctor 0x00AD0100 are EQ to retail. No flag change: an earlier hold thought /Gr was needed; the
  existing fastcall opt-ins do it with the catalog flags. Its _M_fill_insert copy is comdat_cmp IDENTICAL to 0x00ACDB80's (19 shared / 0 differ).
- 0x00AD1A00 self respell -> `??$uninitialized_fill_n@PAVCOptimisedFace@QuadricOptimiserInternals@@IV12@@std@@YIPAVCOptimisedFace@QuadricOptimiserInternals@@PAV12@IABV12@@Z`
  (what 0x00AD54F0 now binds): explicit instantiation on the same headers. RELOCATION_MATCH, LEAFEQ through the HAND copy-ctor pair
  (`??0CElement72_00ad0100@@QAE@ABU0@@Z` -> `??0COptimisedFace@QuadricOptimiserInternals@@QAE@ABV01@@Z`, 0x00AD0100).
- 0x00ACDB80 COptimisedPrimitive::COptimisedPrimitive (copy row, spelling unchanged, in band, not on B_LIST): already on the shared headers; gains
  rebuild_abi.h and one existing opt-in, FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD (STLport's random-access __copy_backward_ptrs ->
  __copy_backward dispatch with plain inline bodies). VC7.1's inliner then keeps __copy_backward_ptrs<COptimisedFace*> 0x00AD19C0 and
  __copy_backward<COptimisedVertex*> 0x00AD7120 out of line as retail does, so its pick-any _M_fill_insert copies for COptimisedFace (0x00AD54F0)
  and COptimisedVertex (0x00AD85D0) are EQ to retail. At HEAD its COptimisedFace copy called a single-type `??$__copy_backward_ptrs@VCOptimisedFace...`
  instance (NEQ to retail 0x00AD19C0) and was comdat_cmp DIFFERENT from the new self. Still RELOCATION_MATCH with /Gr (its catalog flags), pk_all
  NEQ 10 -> 8 (the __copy_backward_ptrs and COptimisedVertex _M_fill_insert NEQs are gone), LEAFEQ (HAND `sp sp -`). (A first gate with the
  fastcall / noinline copy_backward opt-ins as in the self stopped at step 5: they changed the CUniqueVertex / COptimisedVertex copies.)
- comdat_cmp of the new 0x00AD54F0 object: vs 0x00ACDB80 (ported) 19 shared / 0 differ; vs 0x00AD6860 1/0; vs 0x00AD4100 7/0; vs 0x00AD19C0 2/0;
  vs 0x00AD1990 2/0; vs 0x00AD04A0 1/0; new 0x00AD1A00 vs 0x00AD54F0 7/0. No row-local class model is left in the edited rows. Behaviour tests
  are self-contained copies of the old shapes and are left unchanged.

**Names.** grep -F of the full spellings in egor / fablewin / egod_carved: 0 each for all six helper spellings (the PDBs are Dinkumware: they hold
_Uninit_move / _Uninit_def_fill_n for COptimisedFace, no STLport spelling). DESCRIPTIVE.tsv adds the six (`one-source:caller-binding`), also for the
four unedited selves whose spelling becomes the only one bound. ORACLE_EDITS.tsv respells the two stand-in catalog names (0x00AD1A00
`_global::UninitFillN_CElement72_00ad0100_00ad1a00`, 0x00AD54F0 `std::std::vector_InsertFillN_Element72`). Old spellings: TABLE_CHANGES deletes
the seven N00ad54f0 / CElement72 spellings (their only binders were the kit rows; definer_check 0 kept).

**Link items cleared (group 2 wrong binding).** 0x00AD54F0, 0x00AD1A00, 0x00AD04A0, 0x00AD1990, 0x00AD19C0, 0x00AD4100 (all split_unknown).

**Home changes.** None (each self stays the pick-any home of its instance; no copy retired, no strong home added).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00ACDB80 (copy row, in band, not on B_LIST). Nothing out of band. No row in a pause file.

**Moves.** EXPECTED_MOVES.tsv (6): all split_unknown -> agree_descriptive (the build predicts agree_std for 5 and misses 0x00AD19C0, which the tracker
moves; the DESCRIPTIVE lines make them agree_descriptive).

**Left.** 0 lines.

## Landing
- Queue subject: `land: vector<COptimisedFace>::_M_fill_insert 0x00AD54F0 and uninitialized_fill_n 0x00AD1A00 move onto the shared STLport and QuadricOptimiser headers, so the COptimisedFace vector helpers are bound by one spelling each, 3 rows, 6 tracker moves`
- Body: `Link-first group 2 (account B, B2): 0x00AD54F0 was a row-local N00ad54f0 stand-in binding its five STLport helpers by local spellings. It and the uninitialized_fill_n stand-in 0x00AD1A00 are now explicit instantiations on fable_containers.h + QuadricOptimiserTypes.h with existing fastcall opt-ins (no flag change), RELOCATION_MATCH, every helper copy EQ to retail; COptimisedPrimitive's ctor 0x00ACDB80 takes the existing random-access copy_backward opt-in so its _M_fill_insert copies are identical to retail. Six descriptive one-source:caller-binding names, two catalog stand-in names respelt. Built at __BASE__.`
