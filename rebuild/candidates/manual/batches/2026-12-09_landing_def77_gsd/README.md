# Landing def77_gsd (2026-12-09, account A, agent DEF77): CCodeSectionManager::GetSectionDesc

Three rows, bytes unchanged (0x009F0240 GetSectionDesc, 0x009F02C0 LoadSection, 0x009F02F0 UnloadSection; the third was found by the
compile census as a binder of the made-up callee spelling). All three now pass strict as well (none did at HEAD).
- Self 0x009F0240: `QAEABUCSectionDesc@@K` -> the two-PDB private `?GetSectionDesc@CCodeSectionManager@@AAEAAUCSectionDesc@1@K@Z`.
- Binders: the callee in 0x009F02C0 / 0x009F02F0 takes the PDB spelling; in 0x009F0240 `CSectionMap::find` -> the STLport `_Rb_tree::find`
  that landed row 0x009F0D90 defines; the function-local static `s_empty` -> `desc` (the name in both PDB symbol streams; the spelling row
  0x0122A940 already binds); its guard word follows.
- Table: 4 deletes, 2 adds (find at 0x009F0D90, guard at 0x013CAA64). No header, test or catalog change.
- descriptive_names: the 0x013CAA64 line is replaced under the new spelling (style); 0x013CAA54 `desc` added as best-evidence (the PDB-proven
  static name; its scope ordinal differs between the PDBs: 5 in Ego_r, 13 in FableWin, 4 in this compile).
- Tracker: 009f0240 split_fixable -> agree_pdb; 013caa54 split_unknown -> agree_descriptive. Queue lines 3947, 3948, 3961, 3949 close.
- Left open: 0x009F0D90 keeps a second made-up spelling from row 0x009F03B0 (DEF73 debt); 0x009F0E30 and row 0x009F1560 not started.
