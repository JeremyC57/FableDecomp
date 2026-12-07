# BEH58 run nM6 (batch form, R56-2): new tier-1 row NCreatureMode::CModeBlock::Alloc 0x007427B0 (independent)
- Retail: push size 0x20; call operator new; null check; ecx = the new object; call ??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z 0x0073EAC0;
  store the CModeBlock vftable 0x01267C3C; PCreature (+0x1C) = 0 (Ego_r layout, CThingCreatureBase*); return it.
- Form: the landed CModeBasic::Alloc 0x00742460 (its preamble, the user-declared inline CThing& ctor; FableWin / Ego_r name the ctor), plus
  FABLE_RETAIL_CMODEBASE_VIRTUALS: without it the emitted table has 2 slots (vtnortti RETAIL_LONGER). Overrides declared = the retail slots whose
  landed selves are CModeBlock's own (each agree_pdb): GetType, AnimUpdate, FrameUpdate, GetAnimFilter, OnActivate, OnDeactivate (slots 1-6).
- TABLE_CHANGES: 1 add, ??_7CModeBlock@NCreatureMode@@6B@ -> 0x01267C3C, witness the Alloc. R41-1 census first (logs/R41-1_census.txt): every landed object whose
  source names CModeBlock (grep -rlw over all of rebuild/src/compiled: 28 objects, logs/census_sources_full.txt) compiled at HEAD: none defines ??_7 / ??_G / ??0 CModeBlock, so the line exposes only this object's copy.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS (logs/vland_strict.log). Relocation symbols: operator new, the bound CModeBase ctor and the
  own vftable (logs/relocs.txt). objcheck9 bad 0 of 1.
- vtnortti (no RTTI, R56-1): GATE2 OK, 12 slots, slot 0 ??_G bytes EQ (logs/vtnortti.txt).
- pk_all (--row-length): EQ 0 / NEQ 0 / NOADDR 2 (the inline ??0 and the ??_G member COMDATs: no address; no landed object carries them, census above).
- Link with every census object: no LNK2005 names the new object (logs/LINK_R52.txt; the extension's 6 LNK2005 are HEAD pairs among the
  CUserProfileManager rows 0x004093E0 / 0x0040BCA0 / 0x0040C790).
- Tracker + witness (logs/sim_M6): 1 move, 0x01267C3C None -> agree_pdb (the ??_7 line); 1 / 1 RELOCATION_MATCH, 0 rows miss a pair, control reproduced.
  Derived slot lines: DERIVED_TABLE_CHANGES_proposed.tsv (each symbol = the target's landed self); the ??_E line skipped (DERIVED_skipped.tsv).
