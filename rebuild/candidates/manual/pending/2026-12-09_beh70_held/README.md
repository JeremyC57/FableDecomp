# BEH70 held work (2026-12-09)

Agent BEH70 (brief `pending/2026-12-06_alloc_factories/BRIEF_BEH70.md`), coordinator account A. Agent files: AGENT_*.
- Landed (5 records, 34 rows): `batches/2026-12-08_landing_beh70_{hair,list}`, `batches/2026-12-09_landing_beh70_{scripts,scaff}`.
- Held:
  - 0x00743250 / 0x00743B10 (RN69-4, the CHoverAnim `~_List_base` / `~list` pair): no second source for the STLport spelling, and the
    agent found the one source (section order) weaker than BEH69 stated. Evidence: `held_hover/` (LISTPAIRS, SECORDER). AGENT_HELD.tsv.
- Not done (AGENT_DEBT.tsv, queued as PRIORITY beh71):
  - 0x00739E20 `??1CModeBase@CTCCreatureModeManager`: keeps its scaffolding; no row of retail's CModeBase unit emits it
    (`batches/2026-12-09_landing_beh70_scaff` README).
  - The ~21 row-local CModeHoverBase models (5 of them are STLport instantiations: their move touches stlport/*).
  - The 8 nB1 script Alloc families (0x00EE90A0 +7): per class, a header on CLevelScriptNoMasterBase plus the run scripts + scaff form
    (ctor row and Alloc row are an LNK2005 pair today in WatchForHeroDeath and Steal).
  - 0x00743DB0, 0x008E3720 and the beh66..beh60 lines were not reached.
- Name fix handed back: 0x00668B60's made-up binder `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z` in 0x0078E820 / 0x00793D20 /
  0x0096C2E0 / 0x0091EB60 should be `??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z` (Ego_r.pdb + FableWin.pdb).
  Each of the four rows needs a port (inline default ctor and FORCEINLINE operator= the shared header does not spell); then delete the table
  line and close T3 nf303.
- Flags: 0x00DA6240 / 0x00DA6740 / 0x00E7B970 / 0x00E33B00 carry a made-up placeholder `EClothingCoversArea` that can take
  FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM. B's 0x00EEAEF0 was answered in COORDINATION_LOG (it regrades EQUAL; untouched).
