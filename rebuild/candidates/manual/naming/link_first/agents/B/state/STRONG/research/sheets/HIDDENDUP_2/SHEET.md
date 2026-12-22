# HIDDENDUP_2: callers that carry a wrong copy of a helper (11 duplicates of LEFT_SELFLINES_1, and their family)
(SR17, reading only: nothing compiled. Drafts in src/ are NOT compiled. Sources: wt_coord. "Measured" = B7's objects against retail, relocations masked.)

## Names
All 11 homes define the right full name already and are pick-any. They need only their self line (tables.tsv). The names are the ones the callers bind; the self table lacks them because the Leaf comments are cut short.

## Rows to edit: 17, all with a draft
- Forward copy: 00674300, 00a54bb0, 00a81690, 00bdb9f0, 00bdbb70. Today their __copy_ptrs is 25 bytes and calls __copy; retail has the loop in it. `FABLE_FORCEINLINE` on __copy, as the homes have.
- Backward copy: 00ab2e40, 00b7cab0, 0081d200. The same on __copy_backward.
- 00a74ac0: its copy() was a hand-written loop; now the STLport chain of the home 00a74840.
- 00560720: _M_insert_overflow becomes the POD body with fill_n, as in 00568150.
- 0074d600, 007b6ef0, 004ac940, 007b99e0, 007afd10: x and n sit in swapped registers in __uninitialized_fill_n. The element class takes the form of 0074cd10.
- 007af940: __false_type moves into std. 00799cd0: calls 0074cd10 by its real name.

## Other wrong copies in the same files, settled by the same drafts
- 004408a0 in 00560720, 00673ca0 in 00674300, 00a13490 in 00a74ac0, 00a7f9b0 in 00a81690, 0081c360 in 0081d200. 0081d200 now only declares _M_insert_overflow, as its siblings 00ab2e40 and 00b7cab0 do.

## Settled: do not decide again
- Keep the helper bodies visible (except 0081c360): the callers' argument slots depend on it, so "declaration only" is not the first choice.
- Do not edit the homes, and do not port the units to shared headers in this kit.

## If a row does not match
- The five element-class rows: first drop the `item` local, then the destructor. Last form: engine/CIntelligentPointer.h with COPY_ORIGINAL_CHAIN and stlport/fable_containers.h; with that 007c3220 has all three functions equal (measured).
- 0081d200: keep the old _M_insert_overflow body, land the rest, and leave 0081c360 open.
- 00674300, 00a81690, 00a74ac0: without the new copy constructor the listed duplicate is still settled; only the extra one stays.

## Other sheets
- UNINIT_1 edits 00673ca0 and lists 00674300 with "nothing". Any order; the second kit compares the pair.
- HIDDENDUP_VEC settles 004e8c1a. No other sheet names a row edited here. None is in A_INFLIGHT; claim them first (007af940 is in a line of B already).

## Follow-ups
- 00799cd0 has a stand-in self (`??0?$vector@...` without std). 00675b60 binds 00674300 as CArray<CSkeletalMorph>::operator=.
- RETYPE.tsv: the rows whose object has a stand-in name.

## Read or inferred
- Read: sources, retail calls, measured copies. Inferred: that the edited copies equal the homes and that the 17 rows still match; 007b99e0 and 007afd10 have no object to measure.

STATUS: READY TO TRY (compile the 17 drafts, then comdat_cmp every line of compare.tsv)
