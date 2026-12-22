# ANIMENTRY

## Names
- Element: std::pair<unsigned long, CAnimationEntry> (20 bytes): CAnimationEntry is in both PDBs; landed 005e32f0 and 005e39e0 bind these spellings. All five are STLport templates over it.
- 00454404 std::__destroy_aux; 005e0e70 std::__copy_backward; 005e16f0 std::__uninitialized_copy (non-const source, as 005e32f0 binds it); 005e2b30 vector::reserve; 005e2c20 vector::_M_range_insert<pair*>. 005e18b0 std::__copy is right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00454404 (recipe that graded: /opt/fable_lane/p9_b5/handoff_ANIMENTRY/src/00454404.cpp): use the recipe.
- 005e0e70 (recipe that graded: /opt/fable_lane/p9_b5/handoff_ANIMENTRY/src/005e0e70.cpp): use the recipe.
- 005e16f0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_ANIMENTRY/src/005e16f0.cpp): use the recipe.
- 005e2b30 (recipe that graded: /opt/fable_lane/p9_b5/handoff_ANIMENTRY/src/005e2b30.cpp): use the recipe.
- 005e2c20 (recipe that graded: /opt/fable_lane/p9_b5/handoff_ANIMENTRY/src/005e2c20.cpp): use the recipe.

## Headers
- No header edit.

## Settled: do not decide again
- Nothing blocks: the old finding was that 005e0e70 and 005e16f0 cannot stay strong because 005e32f0 emits pick-any copies of them. The recipes make both homes explicit instantiations, which are pick-any, and 005e32f0's copies are IDENTICAL to HEAD's bodies.
- The second unit (the callers above that keep a made-up name for a home) can follow in another kit; none of them gets worse here.

## Read or inferred
- Read: recipes, all callers' sources, trial results.
- 00454404 005e2b30 005e2c20 graded RELOCATION_MATCH. 005e0e70 and 005e16f0 graded MATCH, no differing copy (SR4/RECHECK.tsv, home_*.cpp, same code as the hand-off files).

STATUS: READY
