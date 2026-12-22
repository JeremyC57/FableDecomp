# BLENDTHEME_2: vector<NEnvironmentInternal::CBlendedEnvironmentTheme>::reserve and its two callers
(SR19, reading only: nothing compiled. "Measured" = existing objects read against the retail bytes, relocations masked: the callers' HEAD objects and B7's trial object. Replaces BLENDTHEME.)

## Names (none changes)
- 00889cb0 `std::vector<CBlendedEnvironmentTheme>::reserve(unsigned int)`: STLport form and element type; both callers bind it by this name.
- 008884d0 `CEnvironmentThemePriorityStackEntry::GetLevelTheme`, 008886e0 `...::BlendInLevel`: the landed names. 008889c0 calls both by them.

## Rows to edit (3; opt-ins in rows.tsv)
- 00889cb0: src/00889cb0.cpp, B7's recipe, RELOCATION_MATCH.
- 008884d0, 008886e0: src/, drafts, NOT compiled. The bodies stay, only opt-ins change:
  FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE becomes FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL (__destroy_aux declared only);
  new are FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY, FABLE_RETAIL_STLP_VECTOR_C, FABLE_STLP_OUTOFLINE_UNINIT_COPY.

## Measured in both callers at HEAD (leaves have the retail bytes)
- DIFFERENT and called by the leaf: reserve of the theme vector 201 v 230 bytes (home 00889cb0); __destroy_aux 38 v 86 (home 006b67a0: it calls the declared destructor, the home has it inlined); vector<float>::reserve 148 v 179 (home 00724e30; B7's note does not name this one).
- DIFFERENT, not called by the leaf: _M_fill_insert (0088a180), _Vector_base<float>(n) 56 v 52 (00450e3a).
- resize has the retail bytes of 0088a520, but its erase part calls __copy with T* source, the landed row with const T* (00889830).
- Retail bytes: 00889700, 0088a070, 008873c0, 004408a0, 006b5b00; in 008886e0 also push_back 0088a350.
- The recipe object of 00889cb0 has the retail bytes for reserve, 006b67a0, 00889700, 006b5d80, 006b5b00, 00450e3a and 0050fa40.

## If a caller's leaf moves with the draft (try in this order)
1. __destroy_aux visible instead of declared: FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL + FABLE_RETAIL_PALETTE_THEME_DTOR_IMPLICIT_PASS30 (as the 006b67a0 row). Risk: the implicit destructor may be inlined where the leaf must call 006b5d80.
2. reserve declared only: drop FABLE_RETAIL_STLP_VECTOR_RESERVE and the three new opt-ins. Risk: the header warns that a caller then reloads _M_finish. This also removes the vector<float>::reserve copy.
- Optional, clears the uncalled copies: FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY for RESIZE_OUTOFLINE (landed sibling 00888410 has it); FABLE_RETAIL_STLP_VECTOR_BASE_FLOAT_SIZE_BODY.

## Other landed definers
- reserve: only the two callers. __destroy_aux: the home 006b67a0 and 13 more (006b6f10 006b6ff0 00888a60 00889f00 0088a410 0088a440 0088a490 0088a5b0 0088a5e0 0088a700 0088a860 0088a9c0 0088aa30) are IDENTICAL to the recipe object (B7's comdat_cmp, p9_b7/gate2/pre56_B_SH_GROUPINFO); 0088a070 has the retail bytes too. No other row needs an edit.

## Tables
- No line to add or remove expected: no name changes, and reloc_bindings has 006b67a0, 00889cb0, 00889700, 00724e30 and 0088a520 under these spellings.

## Order and joins
- No join with THEMESTACK, THEMEWEIGHT, THEMEWEIGHT_ASSIGN: no common row; of the CThemeWeight vector the callers emit only size().
- Those three should be one kit (order: THEMEWEIGHT, THEMESTACK, THEMEWEIGHT_ASSIGN): 008893d0, 008895f0 and 00889650 share the element class. THEMEENTRY_COPY (006b6710) is in THEMESTACK: do not build it again.
- Claim 008884d0 and 008886e0. 00889cb0 has a B claim (B5, wave 2) and stands in B7.txt and LANE_B5.txt.

STATUS: READY TO TRY (compile 008884d0 first, then 008886e0, then compare.tsv)
