# Landing def65_mainsb (2026-12-09): Dig / Picklock / OpenChest / GiveHeroItemsFromRewardChest script Mains re-ported onto the script headers (beh71 rest)

Agent DEF65 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF65.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Body re-ports, no name change: 0x00EEA7C0 (Dig), 0x00EEB7B0 (Picklock), 0x00EEC890 (OpenChest), 0x00EEC410 (GiveHeroItemsFromRewardChest),
  each `?Main@...Script@NScript@@UAEXXZ`. Strict goes HEADER_POLICY -> RELOCATION_MATCH PASS for all four.
- Table: 2 deletes (`??1CScriptGameResourceObjectMovieBase@@QAE@XZ` at 0x006E7B80, `??1CScriptGameResourceObjectScriptedThingBase@@QAE@XZ`
  at 0x007E74D0: non-virtual stand-in spellings), 0 adds. No header, test, self or catalog change.
- Gates: pre PASS; lander 4 landed, 0 held; multi-target 21 -> 21; tracker 0 moves, as expected; re-witness (own stage) 4 of 4, control 1 of 1, post PASS.
- **pk findings, waived (identity waiver, as def65_mainsa):** four gained pick-any copies, reach-only, each identical with relocations to a
  copy a landed object already carries (evidence/SYMEQ.txt):
  - `??1CIsThingConscious@NScript@@UAE@XZ` in 0x00EEA7C0 / 0x00EEB7B0 / 0x00EEC890 (hash 821df2a421b1 = landed 0x00EEBDF0 and 0x00EEA020; 25 v 84 bytes at 0x00EF7AB0);
  - `??8?$CBasicString@D@@QBE_NPBD@Z` in 0x00EEC410 (hash dbd51c5863f0 = landed 0x00E46D30; 20 v 88 bytes at 0x004115A0).
- Not applied: the witness derive proposes 10 slot add lines (evidence/witness/derive/SLOT_TABLE_CHANGES_1.tsv); 9 are PDB spellings against
  made-up selves at 0x007E72E0 .. 0x007E7480 on a local model, so they wait on those rows' respell (agent NAME_FIXES).
