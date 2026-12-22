# THINGLIST_CLEAR: std::list<CIntelligentPointer<CThing> >::clear and its callers

## Names
- 004b8050 ?clear@?$_List_base@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXXZ. STLport header form (_List_base owns clear); symbol map and Ego_r list the instantiation; ten landed rows bind it.

## Rows to edit (8; symbols and opt-ins: rows.tsv)
- 004b8050 (recipe: /opt/fable_lane/sr/SR5/recipes/004b8050.cpp): shared header, explicit instantiation; strong -> pick-any (library template, outside rule 3).
- 007223d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGLIST_CLEAR/src/007223d0.cpp): both list members become the header list (Ego_r: ParticleEmitters, IdleParticleEmitters).
- 006d4d40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGLIST_CLEAR/src/006d4d40.cpp): Followers becomes the header list (Ego_r).
- 0071b200 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGLIST_CLEAR/src/0071b200.cpp): ObjectList derives from the header list; begin / end keep the row iterator, so the for_each name stays.
- 007e92d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGLIST_CLEAR/src/007e92d0.cpp): the row list derives from the header list; the globals and GetAllThings keep their spellings (ATEXIT_3 decided that).
- 007fc8e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGLIST_CLEAR/src/007fc8e0.cpp): ExplosionList and Tentacles derive from the header list (Ego_r).
- 0074ab00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGLIST_CLEAR/src/0074ab00.cpp): the free function ClearList(void*) becomes the member call on CreatedCreatures (+18h, Ego_r).
- 00944e80 (recipe: /opt/fable_lane/sr/SR7/recipes/00944e80.cpp): shared lists and pointers; its own `clear` (no value destructor) and its fake copy constructor 00618da0 go: both names come right.

## Settled: do not decide again
- BUILD_NOTES: 004b8050 and 007223d0 after B_LISTSWAP_1. It has landed (004b96f0, 004b8940, 004e0064 and 004e0080 are ported at HEAD).
- LISTCLEAR_1 / B_SH_LISTCLEAR_1 hold other element types: no row in common.
- 007e92d0 is also a "follow" row of ATEXIT_3 (kit B_SH_INVENTORYMAP_VEC): it plans no edit there. Any order.
- Copies of ~list 004b96f0 and ~_List_base 004b8940 may appear in 007223d0: compare them; if one differs, add FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY (exists).

## Read or inferred
- The list defines stand above the first include: engine/CVectorMap.h and other headers already pull in stlport/fable_containers.h.
- Compiled earlier by SR5 / SR7: 004b8050 and 00944e80 match. The six other drafts are only read, NOT compiled.
- Any of the six callers can be dropped alone: then its made-up name still needs its table line. 004b8050, 00944e80 and 007223d0 are the ones that matter for the finding.

STATUS: READY TO TRY (six drafts). Claimed: 004b8050 007223d0 007e92d0; claim 006d4d40 0071b200 0074ab00 007fc8e0 00944e80.
