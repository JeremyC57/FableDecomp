# B_QUADRICS_2 (20 rows now; 00ac8c80 is still open)
**What.** The rest of the quadric mesh optimiser, defined once each. Unit 1 = the file of 00ac92c0 with thirteen strong functions (thin rows 00ac6ce0 00ac6d50 00ac6e80 00ac6f50 00ac70f0 00ac7750 00ac7ff0 00ac82a0 00ac8a60 00ac96e0 00accbf0 00acd960).
Unit 2 = the file of 00aca830 (/Gr) with GetFaceNormal 00ac7cb0 and FindAdjacentFaces 00ac9a60. Single rows: 00aca5f0 00acdb80 00ad4010 00ad04e0 (the used copies left by B_QUADRICS_1).
**Header.** engine/COptimisedPrimitive.h: declarations of the remaining vertices and of UpdateContractions, two opt-ins.
**State.** Trial compiles only: every row but 00ac8c80 MATCH or RELOCATION_MATCH, 0 differing copies (B_QUADRICS_1 left 11 used ones). handgap, labelpre, clash6b, call targets passed before 00ac9a60 and 00acd960 came in.
edits.patch stands on 28533024df06a3550a12d6464270ea6bd5992ef9 PLUS the edits of B_QUADRICS_1 (queued, folder 2026-12-20_b*/B_QUADRICS_1): it does not apply without them. Checked with `git apply --check` there.
**NOT run.** No build, no test, no pre-check on the final set. No README yet. The tests are HEAD's own model tests. HAND.tsv and KIT.tsv do not have lines for 00ac9a60 and 00acd960 yet (source-only rows need a line old = new).
**To do.** 1. Wait for B_QUADRICS_1. 2. Solve 00ac8c80, see below. 3. neqpre had two stops: 00ac7cb0 gained unused copies of 004292c0 and 004294e2; unit 2 defines the increment opt-in
FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 since then, the decrement one (..._DECREMENT_SIZE_BODY) not: check again. 4. HAND and KIT lines, README, pre-checks. 5. Build, gate.
CATALOG_EDITS: 00ac7cb0 - -> /O2 /Oy /W3 /Gr; 00ac9a60 needs the same line now (its row is unit 2's file, which is /Gr), and its thin file has no Flags line.
**Claims.** Held by B: 00ac6f50 00ac70f0 00ac7750 00ac7cb0 00accbf0 00ad4010 00ad04e0 00ac8c80 00ac9a60 00aca830 and the header. 00ac96e0 00ac8a60 00acd960 stand under C's C_LOCALBODIES_2.
**Waiting for it.** C_LOCALBODIES_2 needs the declaration of UpdateContractions in engine/COptimisedPrimitive.h.
**Agreements.** No DIFFCOPY_REF line for 00ad6740. 00ad9f10 stays with C.
**C's two findings on 00ac8a60 and 00ac96e0.** _M_insert 00ad4540 and insert_equal 00ad54b0 are EQUAL to their homes in unit 1; UpdateCost is a strong member of the unit and matches (it was 132 v 121 bytes while FABLE_RETAIL_STLP_MAP was missing).
**00ac8c80 ComputeVertexCost, the open row.** At HEAD it holds strong second bodies of GetFaceNormal 00ac7cb0 (346 v 350) and MakeOrthogonal 00ac7200 (273 v 255). Step 6b stops while the first one stays. Trials (trials/):
- E1: GetFaceNormal only declared: 1597 v 1597, two loads of push_back's copy in another order (edx, eax after the first store). Not cured by 14 other spellings of the loop nor by 1 to 7 dead asserts.
  My reading, not proven: without the body the compiler must assume that the hidden result's address escapes.
- MakeOrthogonal only declared: 1602.
- Inside unit 2 (L, T0): 1627; with the home's MakeOrthogonal (T3): 1645. Cause: unit 2's vector options (SUBTRACT_NAMED_RESULT makes the 1627/1645 difference; NORMALISE_UNPAREN is what the row needs). In T3 MakeOrthogonal is 255 v 255, one multiply with its operands swapped.
**Other failed trials.** One file for both units: they need two different CArray indexers. 00aca830 with GetFaceNormal only declared: 7272 bytes; 00ac9a60: 743. operator+= must be out of line in unit 1 and expanded in unit 2 (helpers marked scaffolding).
**Tools.** ../tools_B6; tools/mk.py is the record of how the texts were made (its inputs are not here; edits.patch has the result).
