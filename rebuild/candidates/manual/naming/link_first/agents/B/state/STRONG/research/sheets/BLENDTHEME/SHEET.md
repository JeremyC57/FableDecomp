# BLENDTHEME

## Names
- 006b67a0 std::__destroy_aux<CBlendedEnvironmentTheme*>, 006b5b00 ~CIDrawEnvironmentTextureSet, 00889cb0 vector<CBlendedEnvironmentTheme>::reserve: all right at HEAD. Only the callees' names inside 00889cb0 change.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00889cb0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_BLENDTHEME/src/00889cb0.cpp): use the recipe.

## Headers
- No header edit.

## Settled: do not decide again
- Order: after B_STRONG_1 has LANDED. 00889cb0 emits a pick-any copy of ~CIDrawEnvironmentTextureSet, and 006b5b00 is strong until then (step 6b would stop).
- 006b6f10 is out of the kit: B_STRONG_1 has its final form. The hand-off source for it is stale.
- 008884d0 and 008886e0 call copies built without the fastcall and implicit-destructor opt-ins. Making them equal is separate work (add PALETTE_THEME_DTOR_IMPLICIT_PASS30, DESTROY_AUX_NOINLINE_FASTCALL, RESERVE_ALLOCATE_AND_COPY); it settles only this family.

## Read or inferred
- Read: sources and opt-ins of all 17 definers, B_STRONG_1's README. 00889cb0 graded RELOCATION_MATCH, 0 differing copies (2 at HEAD); its copies of 006b5b00 (36 bytes) and 006b67a0 (86) have the retail bytes (read from the object).

STATUS: WAITS (for B_STRONG_1; then 00889cb0 is ready)
