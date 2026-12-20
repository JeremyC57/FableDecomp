# LF10_STLPUSH_3: std::vector<CTCShop::GoodsPlace>::push_back becomes an explicit instantiation of the shared container header under its PDB spelling

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF10_STLPUSH_3.tsv`, `logs/edits.patch`). Built at f816076e3f. Gated at f816076e3f: `KIT_LF10_STLPUSH_3_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00778210 `?push_back@?$vector@UGoodsPlace@CTCShop@@V?$allocator@UGoodsPlace@CTCShop@@@std@@@std@@QAEXABUGoodsPlace@CTCShop@@@Z` (was `?_M_insert_overflow@CGoodsPlaceVector@@QAEXPAUSGoodsPlace@@ABU2@ABU__true_type@@K_N@Z`).

**Headers.** None changed. The row explicitly instantiates push_back from stlport/fable_containers.h's vector (via engine/CTCShop.h), with FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY so _M_insert_overflow (row 0x00777FE0) stays a call, as retail.

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation from the shared header; not rule 3), as LF6_STLPUSH_1's seven rows and the landed list<CVertexGroupBlock>::push_back 0x00ADCE10. Held out of LF6_STLPUSH_1 because its implicit pick-any ??0CRightHandedSet copy clashed with the then strong home 0x0049CF80; LF10_RHSCOPY_1 made that home pick-any (all copies identical), so this row now gates. Saved by LF6 (held/STLPUSH_1_00778210), built by LF10.
**Was.** The row modelled STLport locally (a CGoodsPlaceVector struct), so it defined the made-up spelling CGoodsPlaceVector::push_back and bound the overflow path 0x00777FE0 under a made-up name; both take their STLport template spellings (HAND line, ORACLE_EDITS name line).
**Ownership.** link_first ownership; LF10 (lead from main, group 2 binding).

**Link items cleared (1).** group 2 wrong binding: the row now defines the spelling its retail caller 0x00774B40 binds (std::vector<CTCShop::GoodsPlace>::push_back), in place of the made-up CGoodsPlaceVector::push_back.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00777fe0 split_unknown -> agree_std.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: std::vector<CTCShop::GoodsPlace>::push_back becomes an explicit instantiation of the shared container header under its PDB spelling, 1 rows, 1 tracker moves (LF3 kit LF10_STLPUSH_3)`
- Body: `std::vector<CTCShop::GoodsPlace>::push_back becomes an explicit instantiation of the shared STLport vector under its PDB spelling, and binds the overflow path 0x00777FE0 by its template name. Built at f816076e3f: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
