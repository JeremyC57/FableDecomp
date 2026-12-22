# QUESTREGION (homes 004b74e0, 004b7550, 004ba640; callers 004afdd0, 004b3860)

## Names
- 004b74e0 std::__find<const CRegion* const*, const CRegion*>, 004b7550 std::__find<const CRegion**, const CRegion*>: STLport 4.6 _algobase.c; callers 004afd80 and 004b01b0 already bind the first; the header recompile of 004afdd0 and 004b3860 gives the same names and bytes (read).
- 004ba640: self right, already pick-any. No edit.
- 004afdd0 CQuestManager::IsActiveQuestInRegion(const CRegion&) const: Ego_r.pdb 004B4D50, FableWin.pdb 01C55710; landed caller 0049ea40 binds it so (read).

## Rows to edit
- 004afdd0: recipes/004afdd0.cpp (graded, RELOCATION_MATCH); new self; its own strong 35-byte find goes.
- 004b3860: recipes/004b3860.cpp (graded, RELOCATION_MATCH).
- 004b74e0, 004b7550: recipes_draft/ (NEVER COMPILED): explicit instantiation, strong -> pick-any. Precedent: landed 00a7d0e0.
- 004afd80 (ContainsRegion, home): recipes_draft/ (NEVER COMPILED). It is strong today and the recipe of 004afdd0 emits an unreferenced pick-any copy of it (IDENTICAL, compared), which gate step 6b stops. The draft uses the shared header body and a file-local address helper, so it becomes pick-any. Self unchanged.
- 004b01b0: recipes_draft/ (NEVER COMPILED). Its ContainsRegion copy differs from 004afd80 today (45 v 41 bytes, compared); the draft adds the opt-in FABLE_RETAIL_CQUESTMANAGER_CONTAINSREGION_BOOL_ARMS and changes nothing else.

## Settled, do not decide again
- All six edited rows go in ONE kit. 004afd80 and 004b01b0 have no open claim: claim them with the kit.
- 004b3900 (caller of 004b3860) is held by A and binds the right name: nothing to do, no wait.
- Binders 0049ea40, 004b11a0, 005fd0f0 are right: nothing.
- Copies of 0041c7c0 and 0041c7a0 in 004afdd0: homes are pick-any in source, no object on disk. Run comdat_cmp before the build.

## If a draft fails
- 004b01b0 no longer matches with the opt-in: stop and hand back. Its copy cannot stay different once 004afd80 is pick-any.
- 004afd80 fails as a header port: 004afdd0 cannot land with this recipe; 004b3860 + 004b7550 still can, alone.

STATUS: READY TO TRY (compile 004b74e0, 004b7550, 004afd80, 004b01b0)
