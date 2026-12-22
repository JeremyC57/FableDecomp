# VECMEM_ANIMCOMP: CVectorMap<EAnimComponent,..>::LowerBound (home 005DFA50) and the CAnimationEntry::GetComponent family
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 005DFA50 is right: non-const LowerBound with CKeyPairCompareLess (Find through `Components->`, so the map is not const). No home edit.
- All seven GetComponent selfs are right (both PDB name sets, read). FollowingOnAnimFilter, StrikeSpeedMultiplier and the one at 008C7B30 are the non-const `T**` overload; the others are const `const T**`.
## Rows to edit (11; symbols and opt-ins in rows.tsv)
- 005E0300, 00669CB0, 00738980, 00867FE0: whole file becomes the form of landed 005E0280 (header body), with the row's component header.
- 0085AD30, 00867F60, 008C7B30: the same with FABLE_RETAIL_EXPL_RESPONSE_PASS29, which declares and defines the non-const overload in engine/CAnimationEntry.h (used by landed 00867200). Instantiate `GetComponent(CAnimComponentX**)`.
- 008571C0: its `GetSpeedVariation` returning a handle is GetComponent<CAnimComponentStrikeSpeedMultiplier>; the hidden return pointer of the model is the out argument (read: `ret 4`, one pushed pointer, both PDB names).
- 00738F90, 008664F0: they bind the wrong overload of 00738980 and 00867F60; const added in the first, dropped in the second.
- 00733950: one-line respell of its callee 00738F90 (template member), seen on the way.
## Decisions
- Define PASS29 only in the four rows that use the non-const overload: with both overloads visible, a const local would be ambiguous.
- 008571C0: if the plain out-local moves the stack slot, declare `component` at the place where the handle is now; do not bring the handle class back.
- 008664F0 is also in sheet HDR_STRINGEQ and in a running claim of our own (B_ANIMFILTER, 2026-12-22): take it after that kit, re-read the row first.
## Compare before the build (compare.tsv, 26 lines)
Every row with the header body emits a copy of LowerBound. 11 copies are measured SAME (60 bytes, read): 005DD090, 005DEB40, 005E0C60, 005E0CA0, 005E0F00, 005E1420, 005E29D0, 0062F590, 00669BB0, 008664F0, 00867200. Compare the others, first the seven new ones.

STATUS: READY TO TRY (compile the 7 GetComponent rows, then 008571C0, 00738F90, 00733950; 008664F0 after B_ANIMFILTER)
