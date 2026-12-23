# K_VILLAGEFIND the find and erase calls of CTCVillage::RemoveVillageMember: READY, 7 rows; graded and tested 2026-12-23 (SR29)

CTCVillage::RemoveVillageMember and the six `std::find` it calls. No header edit; nothing needed before it.

- **0065f4e2 0065f50a 0065f532 0065f55a 0065f582 0065f5aa** = `std::find` over the village's lists `std::list<CIntelligentPointer<T> >` with a `const CThing*` value, T = CThingAICreature, CThing, CThingBuilding, CThingObject, CThingTrackNode, CThingMarker. At HEAD they are "constructors" of six invented vector classes. The shared text is stlport/fable_algorithm.h with the landed opt-in FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER. Each binds its `std::__find` (0065e6b8 0065e6ed 0065e722 0065e757 0065e78c 0065e7c1) by the name of that row. Strong becomes pick-any.
- **0065b6dd** calls them and the six `list::erase` (0065de1d 004b7ca0 0065ddb0 0065dee4 0065df69 0065e073) by the names of their homes; its private SList and SListIterator are gone.

Copies: the six `find` copies in 0065b6dd are EQUAL to the homes; no differing copy. SR28 need not test them.
Closes by OPEN.tsv: 004b7ca0. Eleven more bindings (five erase, six __find) become right with it.
Claimed by B: all seven.

Rows (7):

- 0065b6dd `<plans>/src4/K_VILLAGEFIND/0065b6dd.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0065f4e2 `<plans>/src4/K_VILLAGEFIND/0065f4e2.cpp`: RELOCATION_MATCH; test PASS; new self ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@0@U10@0ABQBVCThing@@@Z
- 0065f50a `<plans>/src4/K_VILLAGEFIND/0065f50a.cpp`: RELOCATION_MATCH; test PASS; new self ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@0@U10@0ABQBVCThing@@@Z
- 0065f532 `<plans>/src4/K_VILLAGEFIND/0065f532.cpp`: RELOCATION_MATCH; test PASS; new self ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingBuilding@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@0@U10@0ABQBVCThing@@@Z
- 0065f55a `<plans>/src4/K_VILLAGEFIND/0065f55a.cpp`: RELOCATION_MATCH; test PASS; new self ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingObject@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingObject@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingObject@@@@@std@@@0@U10@0ABQBVCThing@@@Z
- 0065f582 `<plans>/src4/K_VILLAGEFIND/0065f582.cpp`: RELOCATION_MATCH; test PASS; new self ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingTrackNode@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingTrackNode@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@0@U10@0ABQBVCThing@@@Z
- 0065f5aa `<plans>/src4/K_VILLAGEFIND/0065f5aa.cpp`: RELOCATION_MATCH; test PASS; new self ??$find@U?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@PBVCThing@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThingMarker@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@0@U10@0ABQBVCThing@@@Z

Names that become equal to the original (18): 004b7ca0 0065ddb0 0065de1d 0065dee4 0065df69 0065e073 0065e6b8 0065e6ed 0065e722 0065e757 0065e78c 0065e7c1 0065f4e2 0065f50a 0065f532 0065f55a 0065f582 0065f5aa.

Lines table: `<plans>/K_VILLAGEFIND_lines.tsv` (7 self, 7 source, 7 test, 18 call, 18 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
