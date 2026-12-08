# BEH64 run uHN (land_scripted): the HoverNormal class unit (2 rows; unblocks nHN 0x00744250)
| row | old self (made-up) | new self (PDB) | sets |
|---|---|---|---|
| 0x008EAC40 | ??0CModeHoverBase@NCreatureMode@@QAE@PAVCThing@@@Z (Leaf partial `??0CModeHoverBase`) | ??0CModeHoverBase@NCreatureMode@@QAE@AAVCThing@@@Z | Ego_r 0x009111A0 + FableWin 0x02AD0600 |
| 0x00744040 | ??0CModeHoverNormal@@QAE@PAVCThing@@@Z (global, CThing*, stand-in base CBase_008eac40; descriptive line) | ??0CModeHoverNormal@NCreatureMode@@QAE@AAVCThing@@@Z | Ego_r 0x00756C70 + FableWin 0x024C04B0 |
- 0x008EAC40: the BEH58 rM4 form (parameter CThing* -> CThing&, base given &thing, full PDB Leaf; row-local models unchanged). vtgate2 output identical to HEAD's.
- 0x00744040: the Bully 0x0073F650 modeunits form (NCreatureMode, shared CAnimFilterOfGroup.h inline ctor), CModeHoverBase declared in the row on the typed
  CModeBase view (CMODEBASE_VIRTUALS) with its 4 CModeBase overrides and 4 own protected virtuals, so ??_7CModeHoverNormal@NCreatureMode@@6B@ has retail's
  16 slots: 14 OK at HEAD, 16 / 16 OK with run uHS (which respells 0x007440E0 / 0x00744110 to the PDB slot spellings). Slot 0: the
  object's ??_GCModeHoverNormal@NCreatureMode@@UAEPAXI@Z is byte-EQ (40) to 0x00744130 (whose self stays the made-up free function: not in this run, NAME_FIXES).
- Retail callers of 0x008EAC40: 0x00744049 (0x00744040, this run), 0x00744177 (Alloc 0x00744160, held), 0x00743DB8 (0x00743DB0, retail's out-of-line
  CModeWalkInAllDirections ctor, no manifest / catalog row).
- TABLE_CHANGES (2): the base-ctor binding (??0CBase_008eac40@@ stand-in -> PDB, witness 00744040) and the ??_7 respell with its R58-3 census
  (evidence/CENSUS_vftables.txt: only 0x00744040 emits either spelling).
- descriptive_names.tsv: delete the 0x00744040 line (DESCRIPTIVE_REMOVE.tsv). Catalog relabels (relabel.tsv) for both rows.
- DERIVED_TABLE_CHANGES_proposed.tsv: 8 slot lines (witness 00744040), PDB spellings, slotscreen ok 8 / 10; the 2 conflicts (slots 12 / 14 onto the made-up
  selves of 0x007440E0 / 0x00744110) are not proposed; ??_E / ?v00@ lines not proposed.
## Gates
- vland --recheck-landed strict headers + strict leaf (catalog relabel in the oracle; logs/vland_s1.log): RELOCATION_MATCH + PASS 2 / 2, no WARN.
- pk_all (worktree PK_post.tsv; main HEAD bindings logs/pk_main.txt): 0x008EAC40 EQ 2 / NEQ 0 / NOADDR 7; 0x00744040 EQ 7 / NEQ 0 / NOADDR 7.
- vtgate2: 0x008EAC40 identical to HEAD (its local v00 model: HEAD debt); 0x00744040 as above, plus the ??_ECAnimFilterBase BAD that every modeunits sibling
  emits (symeq-identical to HEAD's 0x0073FC10 copy).
- Tracker (trksim2): 0x00744040 agree_descriptive -> agree_pdb, 0x008EAC40 split_unknown -> agree_pdb, 0x012687FC agree_std -> agree_pdb.
- Witness (witsim, uHN + nHN, work/uHNn): 0 rows miss a pair. land_check pre (no-claim copy): PASS.
- Fix (advisor check): CModeHoverBase now declares `virtual ~CModeHoverBase();` (0x00743D40), so the object's ??_GCModeHoverNormal copy calls
  ??1CModeHoverBase@NCreatureMode@@UAE@XZ as retail's 0x00744130 calls 0x00743D40 (before, ??1CModeBase@CTCCreatureModeManager@@UAE@XZ; bytes EQ either way).
  Regraded (logs/vland_s2.log), pk unchanged (NEQ 0).
- Not run: wsweep and a link (LNK2005) check; uHN emits no implicit-ctor COMDAT.
