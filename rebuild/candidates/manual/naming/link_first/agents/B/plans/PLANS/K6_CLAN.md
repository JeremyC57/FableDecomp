# K6_CLAN FIND A CLAN MEMBER BY NAME (00567240): READY, 3 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD, frozen (for B_LEFTOVER_1). Account A agreed (passed on by "main", 2026-12-23): 00567240 lands with the opt-in in engine/CTCHeroOnlineScoreboard.h; condition (b) was made for the switch in fable_string.h and is gone.

00567240 is `std::__find` over `list<CTCHeroOnlineScoreboard::CClanMember>`, 00567a40 the `std::find` in front of it, 00563920 (DisplayScoreboardGUI) the caller of 00567a40. 00563920 has the right names already; the two homes follow. The names are instances of the STLport templates with the type that the caller uses.

Header (add-only): engine/CTCHeroOnlineScoreboard.h, new switch FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CLAN_EQ_NAMED_REFERENCES: `CClanMember::operator==(const CWideString&)` with two named references. Without them 00567240 has the same length but two registers are swapped. Text: ORIG_OPEN/newh_K6/engine/. **include/fable_string.h is not touched any more** (the switch FABLE_RETAIL_CWIDESTRINGDATA_EQ_DIRECT is dropped).
- (a) With the switch off the preprocessed text is that of HEAD: all 67 landed files that reach the header (64 sources, 3 tests) were preprocessed to their end with both texts, 67 equal, 0 different, 0 not decided; the control (one more declaration outside the switch) shows in 67 of 67 (SR24/bk/ppcmp.py as repaired 2026-12-23, pp_CTCHeroOnlineScoreboard.out). An earlier run of this script stopped at system headers and proved nothing.
- (b) The object of 00567240 holds a new copy of `??8CWideStringData@@QBE_NABV0@@Z`, 60 bytes, from the unchanged fable_string.h. It is identical to the copy in 00563920 (at HEAD and in the kit). It is NOT the only form at HEAD: 004804de 004830a1 00491ad2 00598463 005cd6b7 hold a 15-byte form (a call of the string compare instead of the expanded text). So the copies differ in bytes between objects at HEAD already; the kit adds one more object with the 60-byte form. The name has no retail address in the last build. In 00567240 only the unused `??8CWideString@@QBE_NABV0@@Z` calls it; `std::__find` calls 00403c60 directly.
- (c) 00567240 has no local models: CWideString, basic_string, the list and CClanMember are the shared ones (lmpre 0).

The header is not in editors/HEADERS.tsv. The header and 00563920 are claimed for B.

For the README: `??8CWideStringData@@QBE_NABV0@@Z`, new in the object of 00567240, equals the copy in 00563920, unreferenced (its only caller in that object is the copy of `??8CWideString@@QBE_NABV0@@Z`, which nothing calls). The 60-byte and the 15-byte form are the same source text under other inlining. If the gate asks in step 5: a no-home copy with 00563920 as emitter.

Closes by OPEN.tsv: 00567240 (1).

## Rows (3)

- 00563920 `<plans>/src_K6_CLAN/00563920.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - two switches added, no other change. At HEAD its used copy of `std::__find` has 94 bytes (the home has 91), and the row stands before the home in address order, so that copy would run. With the switches its copies of 00567240, 00567a40 and of the traits compare 00403c60 are byte for byte the homes'.
- 00567240 `<plans>/src_K6_CLAN/00567240.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??$__find@U?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@std@@VCWideString@@@std@@YI?AU?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@0@U10@0ABVCWideString@@ABUinput_iterator_tag@0@@Z`
- 00567a40 `<plans>/src_K6_CLAN/00567a40.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??$find@U?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@std@@VCWideString@@@std@@YI?AU?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@0@U10@0ABVCWideString@@@Z`
  - call 00567240: `?FindInListRangeTagged@@YI?AUSListIterator@@U1@0ABQAVCWideString@@ABUSInputIteratorTag@@@Z` becomes `??$__find@U?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@std@@VCWideString@@@std@@YI?AU?$_List_iterator@VCClanMember@CTCHeroOnlineScoreboard@@U?$_Nonconst_traits@VCClanMember@CTCHeroOnlineScoreboard@@@std@@@0@U10@0ABVCWideString@@ABUinput_iterator_tag@0@@Z`

Lines table: `<plans>/K6_CLAN_lines.tsv` (3 self, 3 source, 3 test, 1 call, 3 kind, 1 binding, 2 move).

## Names that stay open after this kit

None.

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. split.py: no name that is right today becomes split.
- 00567a40 goes from strong to pick-any (template function); the only other definer, 00563920, is in the kit and equal.
- Copies: no new differing one. 00563920 keeps nine that differ from their homes byte for byte as at HEAD, with the same uses: 00429160 0042913a 004291de 00429b72 00429a62 00429c53 (members of CCountedPointer) and 00429fbe 0042aadc 0042b646 (`list<CActionParam*>`).
