# Landing def65_mainsa (2026-12-09): Follow / Wait script Mains and WatchForHeroDeath re-ported onto the script headers (beh71 rest)

Agent DEF65 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF65.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Body re-ports, no name change: 0x00EEA020 `?Main@CExpression_FollowScript@NScript@@UAEXXZ`, 0x00EEA460
  `?Main@CExpression_WaitScript@NScript@@UAEXXZ`, 0x00EE8FE0 `?WatchForHeroDeath@CGlobal_WatchForHeroDeathScript@NScript@@QAEXXZ`. Each moves
  from a row-local class model onto the headers DEF63 landed; strict goes HEADER_POLICY -> RELOCATION_MATCH PASS for all three.
- Table: 2 deletes (the stand-in lines `?SetPredicate@CScriptBase@@QAEXAAUCIsThingConscious@@@Z` at 0x00CB7920 and
  `?IsActiveThreadTerminating@CScriptBase_Retail@@QAE_NXZ` at 0x00CB7940), 0 adds. No header, test, self or catalog change.
- Gates: pre PASS; lander 3 landed, 0 held; multi-target 21 -> 21; tracker 0 moves, as expected; re-witness run as its own stage: 3 of 3, control 2 of 2, post PASS.
- **pk finding, waived (identity waiver, the 2026-12-06 practice):** 0x00EEA460 gains the pick-any `??1CIsThingConscious@NScript@@UAE@XZ`
  (25 bytes v 84 at 0x00EF7AB0, reach-only, not leaf-referenced). It is identical, relocations included, to the copy the landed 0x00EEA020
  object already carries (evidence/SYMEQ.txt, hash 821df2a421b1). T3 symeq debt, not a new definer.
- Open (agent note): vtgate2 reads BAD for 0x00EEA020 / 0x00EEA460 at HEAD and after; the cause is seven landed rows with made-up selves on
  a local model at 0x007E72E0 .. 0x007E7480 (they go to NAME_FIXES).
