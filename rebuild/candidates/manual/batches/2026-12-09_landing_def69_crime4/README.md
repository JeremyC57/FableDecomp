# Landing def69_crime4 (2026-12-09): SetGameMapActive and AddAnimIndexToAvailableAnimList take their names

Agent DEF69 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF69.md`, scope item 1; closes D-DEF64-6 with crime3), coordinator account A.
Agent README: AGENT_README.md.

- 0x00638180 `?CTCLook_IsTurningBody@@YI_NPAXHH@Z` -> `?SetGameMapActive@CThingMapManager@NThingMap@@IAEXJ@Z`;
  0x0075DCF0 `?IsTurningBody@CTCLook@@QAE_NUArg@@@Z` -> `?AddAnimIndexToAvailableAnimList@CTCCameraPointScriptedSpline@@QAEXJ@Z`
  (both Ego_r + FableWin; the old names were propagated labels). Catalog labels fixed (relabel.tsv). Strict HEADER_POLICY -> PASS on both.
- 0x006381A0 / 0x00638340: binder ports only (made-up CLongSet -> std::set<long>), selves unchanged.
- Headers, add-only: `engine/CThingMapManager.h` FABLE_RETAIL_CTHINGMAPMANAGER_SETGAMEMAPACTIVE; `engine/CTCCameraPointScriptedSpline.h`
  FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ADDANIMINDEX. Coordinator ppid in PPID.txt (differ_raw=0); agent ppid 30 includers same.
- Table: 4 deletes (made-up binder lines at 0x00512DA0 x3 and 0x00638EE0), no add.
- Tracker side effect: 0x00AD3940 (untouched) moves standin -> agree_unverified; it shared the made-up self of 0x0075DCF0 and is still a
  propagated label (F-DEF69-2).
- Open, in the agent's flags: the thing-map selves 0x006381A0 / 0x00638340 / 0x00638310 lack the NThingMap namespace of the PDB names
  (0x00638310 is T3 nf378); the two binder rows keep HEADER_POLICY strict as at HEAD (R-NFB11-3) and 0x006381A0 keeps its one HEAD NEQ;
  the tests of the two respelled rows still model the old stand-ins.
- Gates: in GATES.txt.
