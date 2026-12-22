# HDR_SEARCH
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 004a9da0 (speed, 143 bytes): `public: bool __thiscall CThingSearchTools::GetPBestThing<CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion>, CThingCompare_Nearest, CThing>(CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion> const &, CThingCompare_N...`. Sources: Ego_r/FableWin; 1 landed binders. 
- 004a9e50 (speed, 153 bytes): `public: bool __thiscall CThingSearchTools::GetPBestThing<CFilter_Bind3<CThingFilter_HasTC, CThingFilter_InRegion, CThingFilter_IsRegionEntranceActive>, CThingCompare_Nearest, CThing>(CFilter_Bind3<CThingFilter_HasTC, CThingFilt...`. Sources: Ego_r/FableWin; 1 landed binders. 
- 004acf90 (speed, 140 bytes): `public: void __thiscall CThingSearchTools::GetAllThings<CThingAICreature, std::list<CThingAICreature *, std::allocator<CThingAICreature *>>, CThingFilter_HasTC>(CThingFilter_HasTC const &, std::list<CThingAICreature *, std::all...`. Sources: Ego_r/FableWin; 1 landed binders. 
- 00516830 (speed, 370 bytes): `public: void __thiscall CThingSearchTools::GetAllLeafThings<CThingAICreature, std::list<CThingPhysical const *, std::allocator<CThingPhysical const *>>, CFilter_Bind2<CThingFilter_IsInQuestOrNullQuest, CThingFilter_OverlappingA...`. Sources: Ego_r/FableWin; 1 landed binders. 
- 00518850 (speed, 175 bytes): `public: void __thiscall CThingSearchTools::GetAllThings<CThing, std::vector<CThing const *, std::allocator<CThing const *>>, CFilter_Bind3<CThingFilter_IsInQuestOrNullQuest, CThingFilter_HasTC, CThingFilter_InArea>>(CFilter_Bin...`. Sources: Ego_r/FableWin; 1 landed binders. 
- 006156e0 (speed, 104 bytes): `public: bool __thiscall CThingSearchTools::GetPFirstLeafThing<CThingFilter_AICreatureHasProperty, CThingAICreature>(CThingFilter_AICreatureHasProperty const &, CThingAICreature **) const`. Sources: Ego_r/FableWin; 1 landed binders. GetPFirstLeafThing<CThingFilter_AICreatureHasProperty, CThingAICreature>; the self names other template arguments; no declaration-only switch for this member
- 00615750 (speed, 114 bytes): `public: bool __thiscall CThingSearchTools::GetPFirstThing<CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>, CThing>(CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> const &, CThing **) const`. Sources: Ego_r/FableWin; 2 landed binders. 
- 00617b20 (speed, 138 bytes): `public: void __thiscall CThingSearchTools::GetAllThings<CThingCreatureBase, std::list<CThingCreatureBase const *, std::allocator<CThingCreatureBase const *>>, std::const_mem_fun_ref_t<bool, CThingCreatureBase>>(std::const_mem_f...`. Sources: Ego_r/FableWin; 1 landed binders. 
## Rows: 15 at most to edit (11 certain, 4 only if the compare differs, 0 mode mismatch)
- certain: 004a3740 004a9da0 004a9e50 004acf90 00516830 00518850 00603000 006156e0 00615750 00617b20 006c5e90
- compare first, likely no edit: 0050a650 005fb4b0 005fbea0 005fbfa0
- switches used: FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLLEAFTHINGS_DECL (engine/CThingSearchTools.h); FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGS_DECL (engine/CThingSearchTools.h); FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_DECL (engine/CThingSearchTools.h); FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_DECL (engine/CThingSearchTools.h). Define before the first include of that header.
- have a claim line, ask first: 004a3740 00603000
- also named in a kit or older sheet: 004a3740 (CONVERSATION GETSUBDEF_CENTITYSOUNDDEF GUILDSEAL PUSHBACK_IPTR THINGSEARCH_LISTS UNIT_0066bc10 camera), 004a9da0 (THINGSEARCH_00617780 THINGSEARCH_LISTS), 004a9e50 (THINGSEARCH_00617780 THINGSEARCH_LISTS), 004acf90 (THINGSEARCH_00617780 THINGSEARCH_LISTS), 0050a650 (THINGSEARCH_00617780), 00518850 (THINGSEARCH_00617780), 005fbea0 (THINGSEARCH_00617780), 005fbfa0 (THINGSEARCH_00617780), 00603000 (AICREATUREVEC THINGSEARCH_00617780 mfind_string), 006156e0 (THINGSEARCH_00617780), 00615750 (THINGSEARCH_00617780)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 8 homes and the edited binders)
