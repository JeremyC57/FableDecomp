# AICREATUREVEC (home 00515cc0; callers 006186f0, 00618790)

## Names
- 00515cc0 std::vector<CThingAICreature*>::_M_insert_overflow: self right, already pick-any. No edit.
- 006186f0, 00618790 CThingSearchTools::GetAllLeafThings<CThingAICreature, std::vector<...>, CFilter_Bind2<...> >: new selves in rows.tsv; landed 00603000 binds both so (read).

## Rows to edit
- 006186f0, 00618790: recipes/ (graded by SR4). They then bind 00515cc0 and 0049c780 under the right names. The reloc_bindings line ?PeekTypeList@CThingSearchToolsMethods@@... STAYS: other rows still bind it (tables.tsv).
- 00603000: no recipe. It emits its own CALLED pick-any copies of both callers and they differ (185 v 155, 145 v 155 bytes, compared). Once the callers have the right self, 6b pairs them and stops. The copies must be made equal, or the row must only declare the two functions. No open claim.
- 0052b270: no recipe. Its row-local CResultVector gives a dummy copy of the home (43 v 216 bytes, compared) under a local name. Replace the local model with std::vector.
- 0052b300: same local model. HELD BY A.

## Settled, do not decide again
- All other definers of 00515cc0 in compare.tsv are IDENTICAL: nothing.
- Copies of 0041c7c0, 0041c7a0: homes pick-any in source, no object on disk. Comdat_cmp before the build.
- The recipes also emit a pick-any copy of 0048bc40, whose landed self ?CThing_IsIncludedInThingScans@@YIHPAVCThing@@@Z is wrong. 6b cannot pair it: comdat_cmp with --sym-b. The name fix is a separate follow-up.

## Order
1. Somebody finds a recipe for 00603000 (this blocks the two callers, whatever A does).
2. 006186f0 + 00618790 + 00603000 in one kit.
3. 0052b270 + 0052b300 when A releases 0052b300. They bind a local name, so step 2 does not need them.

STATUS: WAITS (for a graded recipe of 00603000; then for A's 0052b300, for the second part only)
