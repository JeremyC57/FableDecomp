# BEH58 run nM5 (batch form, R56-2): new tier-1 row NCreatureMode::CModeNull::Alloc 0x00742430 (independent)
- Retail: push size 0x1C; call operator new; null check; ecx = the new object; call ??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z 0x0073EAC0;
  store the CModeNull vftable 0x01267588; return it.
- Form: the landed CModeBasic::Alloc 0x00742460 (its preamble, the user-declared inline CThing& ctor; FableWin / Ego_r name the ctor), plus
  FABLE_RETAIL_CMODEBASE_VIRTUALS: without it the emitted table has 2 slots (vtnortti RETAIL_LONGER). Overrides declared = the retail slots whose
  landed selves are CModeNull's own (each agree_pdb): GetType (slot 1, FableWin).
- TABLE_CHANGES: 1 add, ??_7CModeNull@NCreatureMode@@6B@ -> 0x01267588, witness the Alloc. R41-1 census first (logs/R41-1_census.txt): every landed object whose
  source names CModeNull (grep -rlw over all of rebuild/src/compiled: 0x0073B130 RegisterModes, 0x0073EB60 GetType, 0x0073EB70 ??_G stand-in) compiled at HEAD: none defines ??_7 / ??_G / ??0 CModeNull, so the line exposes only this object's copy.
## Gates
- vland strict headers + strict leaf: RELOCATION_MATCH + PASS (logs/vland_strict.log). Relocation symbols: operator new, the bound CModeBase ctor and the
  own vftable (logs/relocs.txt). objcheck9 bad 0 of 1.
- vtnortti (no RTTI, R56-1): GATE2 OK, 12 slots, slot 0 ??_G bytes EQ (logs/vtnortti.txt).
- pk_all (--row-length): EQ 0 / NEQ 0 / NOADDR 2 (the inline ??0 and the ??_G member COMDATs: no address; no landed object carries them, census above).
- Link with every census object: no LNK2005 (logs/LINK_R52.txt).
- Tracker + witness (logs/sim_M5): 1 move, 0x01267588 None -> agree_pdb (the ??_7 line); 1 / 1 RELOCATION_MATCH, 0 rows miss a pair, control reproduced.
  Derived slot lines: DERIVED_TABLE_CHANGES_proposed.tsv (each symbol = the target's landed self); the ??_E line skipped (DERIVED_skipped.tsv).
