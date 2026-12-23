# B_SHAPES_1 (19 rows)
**What.** The shape manager, the emitter thing and their callers use the real classes. The last build closed 15 names (EXPECTED_MOVES.tsv). Rows: rows.txt. Names: HAND.tsv.
**State.** Built at 0930214330: BUILD_OK, 19 rows proven, no residual stop, class tables checked (0 stopping). The patch has the built text.
**Patch.** edits.patch has every row, header and test edit. `git apply --check` passes on 617ea69cba (FullDecomp). Compiler flags are not in it: they stand in CATALOG_EDITS.tsv (0x0082FB90 gets /Gr).
**Stopped last.** The copy check on an EARLIER build: vector<C3DVector>::operator= (home 0x0075B8D0) in 00761200 00761f40 007624e0 00762e10 called _M_allocate_and_copy as public. Cured in 0x007624E0's source with FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22 (protected, as the home 0x0075B800 has it), then built again.
**NOT run.** Every check after the last build (leafeq over the kit, copies, tests, step 5, 6b, pre-check, 7b, orphans) and the gate. So the cure is not confirmed by the copy check yet.
**To do.** 1. Checks, gate. 2. README: it counts 17 names; 00453554, 00765210 and 01380104 are not in the moves, 013bad80 is in the moves only.
**Waits for.** Nothing.
**Claims.** The rows of rows.txt, engine/CTCShapeManager.h, engine/NShape_STLHelpers.h (add-only opt-ins).
**Waiting for it.** None known.
**Agreements.** None beyond the general rules.
**Cures and failed trials.** For the specialization in the README: extern template of the two gives 192 bytes and another store order; FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY is off under the define that the row needs. 0x0096C2E0's copy is booked in PK_DEBT.tsv.
**Left out.** Drafts of 0x007B4F20 and 0x007B5030 (the vector copy of the crime bribe records) lie in ../plans/B4_DRAFTS; they are no part of this kit.
**Tools.** tools/ (the kit's own fix.py, cat.py and so on; paths say LANEROOT) and ../tools_B4. The most useful before a build: puritypre.py, rescheck.py, funcs.py (landed include rows without an OPTION_S line), gained.py, anystrong.py, homefresh.sh (a home object older than the newest landing gives false stops).
