# TREE_BUILDING_FIND: 00513420 is find of map<CThingBuilding*, list<CThingAICreature*> >
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00513420 ??$find@PAVCThingBuilding@@@?$_Rb_tree@PAVCThingBuilding@@U?$pair@QAVCThingBuilding@@V?$list@PAVCThingAICreature@@V?$allocator@PAVCThingAICreature@@@std@@@std@@@std@@U?$_Select1st@U?$pair@QAVCThingBui. Both callers (CMapSimBuildingDef 005003E0, 00502E90) use this map; ruling D1: _Rb_tree::find is a member template.
## Rows to edit (2; symbols, drafts and opt-ins: rows.tsv)
- 00513420 (home): explicit instantiation of the shared member template (draft in src/, form of landed 0069cf90); replaces the stand-in CRetailTree_ulongkey
- 00502e90: one opt-in: FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE (draft in src/). The body of find is the same text, so no code change is meant
## Header edits
- none
## Settled, do not decide again
- Same map as TREE_BUILDING (SR20) and HDR_MAPINDEX_3; no row in common except 00502e90, which is only a binder there. Any order.
## Read or inferred, other groups
- 00502e90 is a binder/definer in five other sheets (see SHARED_ROWS.tsv): put this one line into whichever kit edits the row first.

STATUS: READY TO TRY (compile 2 rows; the name of 005003e0 waits for A)
