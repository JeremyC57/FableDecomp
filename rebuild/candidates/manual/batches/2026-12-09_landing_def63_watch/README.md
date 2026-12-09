# Landing def63_watch (2026-12-09): the CGlobal_WatchForHeroDeathScript family, Main included, moves onto a new header (beh71 nb1)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- New header engine/CGlobal_WatchForHeroDeathScript.h. It is new, so it had no prior includers.
- 8 rows, in the same form as def63_dig, plus Main 0x00EE8F50:
  - Alloc 0x00EE90A0 uses CTOR_INLINE.
  - The ctor 0x00EE8E80 and ??_G 0x00EE90D0 become thin rows.
- SELF_SYMBOLS: 8. No table lines, no tracker moves.
- Gates: pre PASS; lander 8 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK (3 NEQ debt lines, each
  also NEQ at HEAD); re-witness 3 of 3; post PASS.
- Not in the run: WatchForHeroDeath 0x00EE8FE0, a local CScriptBase stand-in (agent DEBT.tsv).
- This is the last of the eight nB1 script families (steal, follow, wait, dig, picklock, givechest, openchest, watch).
