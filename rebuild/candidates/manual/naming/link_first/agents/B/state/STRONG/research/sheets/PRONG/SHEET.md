# PRONG

## Names
- Element: CDefendingCombatantInfo::CProng (28 bytes), the element of CCombatRing::Prongs in Ego_r and FableWin (B_CAMERATAG_1's README has the evidence). All names are STLport templates over it.
- 006f0640 std::__copy<const CProng*, CProng*, int>; 006f14a0 std::__uninitialized_copy<const CProng*, CProng*>; 006f2b00 std::_Destroy<CProng*>; 006f3c20 vector<CProng>::operator=; 006f20a0 vector<CProng>::vector(const vector&).
- Second source for 006f3c20: landed 006f4470 binds this spelling. For 006f20a0: landed 006f40a0 006f40f0 006f4140 006f4930 bind this spelling.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 006f0640 (recipe that graded: /opt/fable_lane/p9_b5/handoff_PRONG/src/006f0640.cpp): use the recipe.
- 006f14a0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_PRONG/src/006f14a0.cpp): use the recipe.
- 006f2b00 (recipe that graded: /opt/fable_lane/p9_b5/handoff_PRONG/src/006f2b00.cpp): use the recipe.
- 006f3c20 (recipe that graded: /opt/fable_lane/p9_b5/handoff_PRONG/src/006f3c20.cpp): use the recipe.
- 006f20a0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/PRONG/src/006f20a0.cpp): SECOND STEP, not in the first kit: explicit instantiation of the copy constructor with the opt-ins of 006f14a0 (draft). Blocked by landed 006f4d00, see Decisions. Until then it keeps a wrong name for 006f14a0, as at HEAD. [no claim line yet: claim it]

## Headers
- No header edit.

## Settled: do not decide again
- Order: after B_CAMERATAG_1 (B4) has LANDED. It holds 006eff60 006f10f0 006f1180 006f3f00 006ec380 006f4d00; none of them is edited here. Before that, step 6b stops: 006eff60 is strong at HEAD and 006f3c20 emits a copy.
- 006f10f0 and 006f14a0 have the same body. What separates them: 006f10f0 is called by the growth function 006f3f00 with non-const pointers (<CProng*, CProng*>), 006f14a0 by operator= and the copy constructor with const pointers.
- 006f20a0: once it takes its real name as a pick-any copy, 006f4d00's 109-byte copy of the same name stops the kit. 006f4d00 is in B_CAMERATAG_1; what makes it equal is FABLE_STLP_OUTOFLINE_UNINIT_COPY (retail 006f20a0 calls 006f14a0) or FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY there (no copy). Ask B4 to try the latter while the row is open.
- Sheet OVF_PRONG (006f3260, 006eb8a0) is another vector (pair<C3DVector, bool>): no row in common.

## Read or inferred
- Read: sources, recipes, B_CAMERATAG_1 README draft and row list, engine/CDefendingCombatantInfo.h, both indexes.
- The four recipes graded RELOCATION_MATCH with no differing copy on 5d16e89af8 plus the header stage. The recipes' copy of 006eff60 has its 77 retail bytes (read from the object of 006f3c20). Inferred: that the 006f20a0 draft matches.

STATUS: WAITS (for B_CAMERATAG_1; then the four graded recipes are ready; 006f20a0 waits for a change in 006f4d00)
