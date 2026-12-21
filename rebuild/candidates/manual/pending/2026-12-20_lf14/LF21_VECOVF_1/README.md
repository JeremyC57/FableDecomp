# LF21_VECOVF_1: Four STLport vector growth-insert instances leave their CUnprovenElement placeholder element types for the element types their callers bind

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_VECOVF_1.tsv`, `logs/edits.patch`). Built at 0fa794a277. Gated at 0fa794a277: `KIT_LF21_VECOVF_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00514F40 `?_M_insert_overflow@?$vector@PBVCTCCreatureGenerator@@V?$allocator@PBVCTCCreatureGenerator@@@std@@@std@@IAEXPAPBVCTCCreatureGenerator@@ABQBV3@ABU__true_type@2@I_N@Z` (was `?_M_insert_overflow@?$vector@PAVCUnprovenElement_00514f40@@V?$allocator@PAVCUnprovenElement_00514f40@@@std@@@std@@IAEXPAPAVCUnprovenElement_00514f40@@ABQAV3@ABU__true_type@2@I_N@Z`), 0x006422B0 `?_M_insert_overflow@?$vector@PAVCPrimitive@NGraphicAppearance@@V?$allocator@PAVCPrimitive@NGraphicAppearance@@@std@@@std@@IAEXPAPAVCPrimitive@NGraphicAppearance@@ABQAV34@ABU__true_type@2@I_N@Z` (was `?_M_insert_overflow@?$vector@PAVCUnprovenElement_006422b0@@V?$allocator@PAVCUnprovenElement_006422b0@@@std@@@std@@IAEXPAPAVCUnprovenElement_006422b0@@ABQAV3@ABU__true_type@2@I_N@Z`), 0x00765130 `?_M_insert_overflow@?$vector@PAVC3DVector@@V?$allocator@PAVC3DVector@@@std@@@std@@IAEXPAPAVC3DVector@@ABQAV3@ABU__true_type@2@I_N@Z` (was `?_M_insert_overflow@?$vector@PAVCUnprovenElement_00765130@@V?$allocator@PAVCUnprovenElement_00765130@@@std@@@std@@IAEXPAPAVCUnprovenElement_00765130@@ABQAV3@ABU__true_type@2@I_N@Z`), 0x0044BE80 `?_M_insert_overflow@?$vector@PAVCPlayer@@V?$allocator@PAVCPlayer@@@std@@@std@@IAEXPAPAVCPlayer@@ABQAV3@ABU__true_type@2@I_N@Z` (was `?_M_insert_overflow@?$vector@PAVCUnprovenElement_0044be80@@V?$allocator@PAVCUnprovenElement_0044be80@@@std@@@std@@IAEXPAPAVCUnprovenElement_0044be80@@ABQAV3@ABU__true_type@2@I_N@Z`).

**Headers.** none. Explicit instantiations of stlport/fable_containers.h vector::_M_insert_overflow (FABLE_RETAIL_STLP_VECTOR + _VECTOR_C; the landed 0x004408A0 form).

**Source.** main 2026-12-21 scope update: STLport helper ports by container family, group-2 split_unknown rows with one clean STLport spelling first (FEASIBILITY R8a).
**Binders.** 0x00518340 and 0x007621C0 compile from shared headers; 0x00642440 and 0x0044A1A0 are row-local STLport models whose spelling still names a concrete element type (their pick-any copies are comdat_cmp IDENTICAL to the rows').
**Rows.** All four RELOCATION_MATCH (try at HEAD).
**Home changes:** none. **Header changes:** none.
**Tracker.** All four rows score agree_std (plain std:: instance spelling; MOVES_ADD); the descriptive_names lines record the caller-binding basis.
**Held.** 0x006F25A0 and 0x0088CC20: their row-local binders 0x006EAB00 / 0x0088CF20 emit referenced differing pick-any copies (6b CLASH); follow-up kit with R4b declarations.

**Link items cleared (4).** group 2 split_unknown: each row's self spelling becomes its only caller's spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 0044be80 split_unknown -> agree_descriptive; 00514f40 split_unknown -> agree_descriptive; 006422b0 split_unknown -> agree_descriptive; 00765130 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Four STLport vector growth-insert instances leave their CUnprovenElement placeholder element types for the element types their callers bind, 4 rows, 4 tracker moves (LF3 kit LF21_VECOVF_1)`
- Body: `Four vector growth helpers take the STLport names their callers already use instead of placeholder element types. Built at 0fa794a277: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
