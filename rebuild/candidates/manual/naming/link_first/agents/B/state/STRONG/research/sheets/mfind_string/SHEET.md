# mfind_string (covers mfind_string_0042bef2, _005beb57, _00666850, _0098a9a0, _009d4f90)
## Names
- 0042b467 _Rb_tree<CCharString, pair<const CCharString,long>, ...>::_M_find<CCharString>: STLport 4.6 _tree.h member template (read) and 20 landed binders (read). Self right, pick-any, size mode, 92 bytes, home not edited.
- 0042bef2 map<CCharString,long>::find const: STLport 4.6 _map.h (read); 14 landed objects use the spelling (read). Self changes from _SetMiniMapRegionExitTextOffsetX@8.
- 00666850 ?GetPhonemeAnim@CThingCreatureBase@@MBEKABVCCharString@@@Z: both PDB name lists (read). Self changes.
## Rows to edit (sr/SR10/recipes/<addr>.cpp, all RELOCATION_MATCH on the merged headers)
- 0042bef2: explicit instantiation of the shared header.
- 005beb57, 0098a9a0, 009d4f90: local maps replaced by std::map<CCharString,long>; they only refer to the home, no copy.
- 00666850: same; in the recipe replace FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_HANDLE_SIZE_BODY by FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY (B_STRONG_HDR_1 README).
## Compare first (no compile of a row needed beyond HEAD objects)
- Copies of 0042bef2 under its new name: 0041e6d3 IDENTICAL (called). 00490be0, 00603000, 0064a639 differ (22, 21, 22 bytes v 20) but nothing in those objects calls them: list them, they are pre-existing copies of a new self (EXTRA_RULES, 2026-12-16).
- Not compared, no object at hand: 00463334 004fe510 0064a9c8 006e3780 006e77f0 007329e0 0082ba00 0082be60 0098b390. 004fe510 006e3780 007329e0 0082ba00 0082be60 0098b390 have no size pragma, so their copy is probably 22 bytes (inferred). An unreached one is listed; a reached one stops the gate.
- If a reached copy differs: leave 0042bef2 out (its present self and binding line stay) and land the other four rows, which do not need it.
## Settled
- Differing copies of 0042b467 in 0041e6d3 00490be0 00595cc1 00603000 0064a639 00cbfb7d (73 to 83 bytes) are at HEAD already, no row of this kit changes them.
- 009d4f90 calls 00519230 as the 4-argument std::map operator[]; reloc_bindings has the line (witness 00cbfb7d). The self of 00519230 is the 3-argument form: follow-up, not this kit.
- 0129aaf4: the recipe says ?NullChar@CCharString@@1DB; keep the g_emptyString line, 009cc750 uses it.
- No other sheet touches these rows; claimed by B.
## Tables and tests
tables.tsv holds the lines; respell_batch writes self_symbols, a reloc_bindings line leaves when its last binder is respelt (note column says KEEP where another row still needs it). Each row's test (rebuild/tests/<same path>_test.cpp) holds a copy of the row text: respell it with the row.

STATUS: READY TO TRY (all five recipes match; only the nine copies of 0042bef2 listed above must be compared)
