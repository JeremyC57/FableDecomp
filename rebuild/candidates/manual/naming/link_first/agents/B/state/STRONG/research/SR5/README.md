# SR5: `_M_insert_overflow`, find / FindString, EqualRange, FindAllMessages, 2026-12-22

34 rows, all with a name (PROPOSALS OK: 34 PROVEN; 8 from a PDB name set, 26 STLport spellings whose element type is proven). Two pdb rows (004ad780, 00617970) are in one PDB only.
44 route lines (41 callers' lines and 3 rows without a route caller): 37 TRIED_OK, 7 TRIED_DIFF, 0 OPEN. Grades come from recheck.py (RECHECK.tsv): 55 of 61 recipes OK.
All 7 TRIED_DIFF lines match retail in the graded function; what fails is a gained pick-any copy (six lines) or, for 0071cf70, one copy of 00720f40 in the home trial (try/h_0071cf70.cpp).

## Recipes that generalise
- Overflow: FABLE_RETAIL_STLP_VECTOR + FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE + the real element type. Non-POD elements add UNINIT_COPY_FALSE_FASTCALL_PASS26 or the OUTOFLINE_UNINIT pair.
- Tree find: FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE (ruling D1); no caller needed the non-template form.
- vector erase called out of line: ERASE_OUTOFLINE, not ERASE_NOINLINE (the visible body leaves a wrong copy).
- Template member bodies take the optimise state at the END of the file: a trailing `#pragma optimize("s", on)` gives size-mode copies and keeps a speed-mode leaf.
- GetAllLeafThings: LEAFBODY + SCANINCLUSION_ISALIVE + FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE, and OVERFLOW_OUTOFLINE for a vector result.
- Where retail compiled the caller with the callee's body in sight, a declaration alone cannot match (0063e950, 00af56e0, 009f03b0).
- CTavernGameDef.h hangs the compiler without the define and include set of 007cf7e0.

## Rows edited per kit_group (* = the home row itself)
- OVF_NAV: 006cc6b0; OVF_CREATURE: 007fdb10
- OVF_PRONG: 006eb8a0 006f3260*
- OVF_MESH: 00706c90
- OVF_ROUTE: 00a1d5d0; OVF_AREA: 00820b80
- OVF_COIN: 008efa00
- OVF_SHADER: 0098b860; OVF_BLEND: 00abcc80
- OVF_ZSPRITE: 00babf70 00bac720*
- MORPHS: 0071c120* 0071cf70*
- LISTCLEAR: 004b8050* 007223d0
- PARTICLE: 00af5090* 00af56e0
- STREAMINFO: 00a5e900* 00a91180 00ab4450* 00ab4540
- GROUPRANGE: 00ad9470
- EXITRANGE: 007e9360 007e93c0 007e9410
- SUITFIND: 005b413d 005ba986*
- DEEDFIND: 006c5920 006c59a0 006c59e0 006c5a50 006c5f80 006c77e0*
- SHOPFIND: 007726b0 00772720 00772790 007727e0 00777170*
- WEAPONFIND: 008e6fb0* 008e7040
- SECTIONFIND: 009f0240 009f03b0 009f0d90* 0122a940
- NAVFIND: 00a778d0 00a7f830*
- ALLMESSAGES: 005fc0c0 0089ac80 008a9ae0
- MAPCHUNK: 00ac0e50* 00ac0ee0* 00ac1160
- MARKERFIND: 0082a340 0082c720*
- STRINGS: 004b0160 004b2fe0 004b3810 004b8770* 00aebaf0
- ROUGHAREA: 0063e950
- LEAFHOUSE: 004a0370 004ad780*
- LEAFMARKER: 00606300 00617970*

Edited rows outside the lanes, to be claimed: 004b0160 006c5a50 006c5f80 007223d0 00772720 007727e0 009f0240 0122a940.
Account A holds 004b2fe0: STRINGS can land without it, because the name of 004b8e40 does not change.
Rows marked "own spelling, may follow later" in ROUTES.tsv bind a different stand-in and are not needed by the kits.
HIDDEN.tsv: of the first 15 lines, 14 already use the right name and 0122a940 is edited in SECTIONFIND (recipe matches). The rerun adds five for 00a7f830: other addresses' own selves, not reached.

## Rulings needed
1. 0063e950, 00af56e0: may a caller gain NEQ pick-any copies that the landed home row already emits (as was accepted for 0067cb20)?
2. 009f03b0: two unreferenced copies (less<CCharString>, CCharString operator<), present in other landed rows that use FABLE_RETAIL_CCHARSTRING_LESS_INLINE.
3. Rule 3 homes 00ac0e50, 00ac0ee0, 00af5090: header body opt-in plus address-of helper, recipes match.

## Weak points
- 00ab4540: its one NEQ copy should go once the six 00a5e0a0 binders are respelt; not tried.
- 007e9360, 007e93c0, 007e9410: the new static DistMap must be bound to 0x013BAF00; check it.
- 006f3260 and 004b8770: a shared-header home did not match (packed 13-byte pair; size), so change only the spelling in the landed source. Not tried.
- 006eb8a0: the PDB class is CDefendingCombatantInfo::CCombatRing and the method is const; the recipe keeps CCombatRing and QAE.
