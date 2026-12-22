# TREE_BUILDING: map<CThingBuilding*, list<CThingAICreature*> >, its iterator, list and pair members
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names (full symbols in rows.tsv)
- 0050F850 ++ and 0050E0B0 --: `_Rb_tree_iterator<pair<CThingBuilding* const, list<CThingAICreature*> >, _Nonconst_traits<..> >`; bound so by landed 0051B1E0 and 0051AAC0 (read).
- 00513B60 (self says list<long>) is list<CThingAICreature*>::_M_insert_dispatch: its three landed callers 00515E50, 00517590, 0051BF90 are all members of this map (read). The list<long> instance has its own home, 005794C3 (bound by 00706B50, read).
- 00517590: the allocator argument is added; landed 0051AA00 binds that name (read).
- 00516F10: `??_G` of the pair (inferred: list destructor call at +4, delete on flag 1, address among the members of this tree).
- 00519560: map::erase(iterator) (inferred from the owner of 0051A2F0 and 0051B720; precedent for map::erase twins: 005E8F50, 00792640, 009F0E80, 00797A60).
- 004AB4F0: `~_List_base`, already right (body with code; rule of sheet LISTDTOR). No edit.
## Recipe, in this order
1. 0050F850, 0050E0B0: iterator form of 00AD0A30 / 0050DF80. 0051B1E0: hinted form of 00756790. 0051AAC0: form of 005E91C0.
2. 00513B60: change only the element type of the row text; the shared instantiation is second choice.
3. 00515E50, 00517590: shared list, dispatch declared only (FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33), so that no copy of 00513B60 is emitted.
4. 00519560: shared map with TREE_ERASE and TREE_ERASE_BODY. 006C5E90: local CThingList -> std::list<CThingAICreature*>; its callee 004ACF90 is the CThingAICreature instance (read).
## Other sheets and holds
- 00516F10 is HELD by A: leave it out until A releases it; its present stand-in binding of 004AB4F0 stays in the table.
- 00517590 is also the home row of LISTDISPATCH_2 (name only, same new name): do it there or here, once. If LISTDISPATCH_2 lands first, only its dispatch spelling is left for this kit.
- 0051BF90 belongs to HDR_MAPINDEX_3: that kit goes FIRST, then this one. Until then its spellings of 0051B1E0, 00513B60 and 004AB4F0 stay in reloc_bindings.tsv.
- 006C5E90 is a binder in HDR_SEARCH for another callee: run after it, or re-read the row.
- 0051A2F0 and 005003E0 are held by A; nothing to do now.
## Compare before the build (compare.tsv, 33 lines)
- Nine rows define the list<long> dispatch: they leave this name with the kit, no comparison.
- 00502E90 already measured SAME for ++, --, dispatch and ~_List_base; the measured ~_List_base copies are all SAME (62 bytes, read).
- 005029A0, 00511CE0 and 0051B880 are not measured: compare.

STATUS: READY TO TRY (compile 9 rows without 00516F10; after HDR_MAPINDEX_3 and LISTDISPATCH_2)
