# THINGSEARCH_LISTS
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names (PDB sets)
- 004acd70 `CThingSearchTools::GetAllThings<CThing, std::list<CThing*>, CThingFilter_HasTC> const`; four landed rows bind it.
- 008ac5d0 `GetAllThings<CThingDeadCreature, std::list<CThing*>, CThingFilter_None> const`; 00894ec0 binds it.

## Rows to edit (6)
- 004acd70, 008ac5d0: sr/SR6/recipes/homes/<addr>.cpp (address of the shared template; strong -> pick-any).
- 00894ec0: sr/SR6/recipes/00894ec0.cpp. Its strong 24- and 19-byte stand-ins go.
- 004a3740 (claimed B): landed text plus FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD and FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE. Do NOT take SR12's recipe here; that is GUILDSEAL's.
- 006992a0 (claim): landed text plus these two and FABLE_RETAIL_CTHING_STATTYPEFLAGS.
- 005064c0 (claim, not tried): port to shared headers. Local std::list / vector -> stlport/fable_containers.h (vector<long>::_M_insert_overflow 00440990 must stay visible and called); CThing, CThingSearchTools, CThingFilter_HasTC with the opt-ins of recipe 004acd70; CWorldMap.h with FABLE_RETAIL_CWORLDMAP_POPULATE; CWorld.h (PeekThingSearchTools); CTCCrateStack.h with FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS; CTCVillage.h with FABLE_RETAIL_CTCVILLAGE, _APOLOGISE (declares CreateDummyVillagersIfNecessary) and FABLE_RETAIL_VILLAGE_CRATE_TASKS_PASS33; NProgressDisplay.h. `PopulatedOnce` is `HasBeenInitiallyPopulated` (+0x7a) there; `World` is a reference.

## Settled
- Read in B_STRONG_3's README: B5 tried the opt-ins on 004a3740 and 006992a0; copies IDENTICAL, leaves still match.
- comdat_cmp IDENTICAL (read): both homes in the recipe object of 00894ec0.
- 004acd70 can take its name only when 004a3740, 006992a0 and 005064c0 are all equal; 008ac5d0 has no other definer, but 00894ec0 calls both, so it waits too.
- GUILDSEAL has the same parent 004a3740 (home 0049c9b0). Land this group first: two defines, no thin row; GUILDSEAL then builds on that text.
- 006992a0 is in no other group; camera's unit does not touch it.

STATUS: READY TO TRY (compile 005064c0; its copy of 004acd70 must become IDENTICAL)
