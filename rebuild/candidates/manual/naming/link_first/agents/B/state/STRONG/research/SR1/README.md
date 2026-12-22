# SR1: STLport helper copies carried by _M_insert_overflow / _M_fill_insert callers

All grades are trial grades (try.sh in the private tree `x/`). Nothing was gated, linked or landed.

## Counts
- 27 rows: 25 PROVEN (24 std, 1 pdb), 2 OPEN. 17 of the PROVEN rows change their self; 8 keep it (0057f279 0057f338 005b1479 005baf28 005f7c13 0067c720 0067c8b0 006cab60).
- Home rows: every row's own body matches from the shared headers under the proposed spelling. Sources in `recipes/home/` (22); 005b3275 has its caller recipe, and the four
  CBlurredAttitudesDef rows come out EQ from the parent `recipes/0067cb20_0067cc50_diff.cpp` (alone, 0067c9f0 and 0067ca70 also emit a wrong 0067c520 copy).
- 32 (row, caller) lines, 15 callers: 25 TRIED_OK (HEADER 18, OPTIN 7), 7 TRIED_DIFF (all route OWNER).

## Recipes that generalise
1. Size-mode TU: `#pragma optimize("s", on)` at the top (no "y" off), FABLE_STLP_OUTOFLINE_UNINIT_COPY / _FILL_N, FABLE_RETAIL_STLP_VECTOR, stlport/fable_containers.h,
   the real element header, ONE explicit member instantiation. Speed-mode TU: the same without the pragma.
2. _M_fill_insert adds VECTOR_OVERFLOW_DECL_ONLY, FILL_NOINLINE, RANDOM_ACCESS_COPY_BACKWARD, COPY_BACKWARD_NOINLINE.
3. An out-of-line `_Construct` in the output: FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27, with fable_compiler.h included first. An odd `_M_clear` copy: STLP_VECTOR_CLEAR_DECL.
4. Templates take the optimize state in force at the END of the file, not where the header is included. A size-mode copy inside a speed-mode TU therefore needs an explicit
   specialisation under the pragma (CEngineTextureDecal_STLHelpers.h, CTCHeroMorph_SerialiseOwners.h), or the parent-row route.
5. vector::operator= : STLP_VECTOR_C + COPY_PTRS_FALSE_NOINLINE.

## OPEN
- 00593800, 0059382b: the recipe matches, but the element type is the one of the pair copy ctor 00592dfb. That address and its byte twin 005f8578 carry the same self today
  (CHeroAbilityDef). Both element types are real in the PDB sets. CHeroAbilityDef has an owning member (CTCInventoryAbilities::Abilities); CContextSensitiveItemDef has none.
  Retail evidence for CContextSensitiveItemDef at 00592dfb: the vector is a local of 00591b7f, filled from GetSubDef 005933c8, whose code pushes the string
  "CContextSensitiveItemDef" (0x012358cc). 005f8578 is called only from 005f8c95 005f9146 005f938d.

## Rulings needed
1. 00592dfb element type (above). It decides 00593800, 0059382b, caller 00594d36.
2. 0057a3a2: strong home to pick-any (rule 3), thin row of 00580928. With the copy ctor only declared 00580928 is DIFFER 229v227; with the body visible it matches.
3. CBlurredAttitudesDef unit: accept one unreferenced ??4CDefClassBase copy (NEQ to 00431f10), byte-identical to the one landed 0067c520 emits (md5 of code + relocations equal).

## Corrections to earlier leads
- 00565400 / 00565440 / 00569450: the key is float, not int. push_back 005699e0 binds pair<float,CWideString>; no PDB set has pair<int,CWideString>.
- 005924d0 / 005924f4 / 00593f39: the element is the nested class CTCInventory::CContextSensitiveItem, member IAE (same answer as NR4).

## Not checked
No link test, no census over other includers of the three edited headers (all three edits are guarded opt-ins, off by default). Binder respells are listed, not tried.
