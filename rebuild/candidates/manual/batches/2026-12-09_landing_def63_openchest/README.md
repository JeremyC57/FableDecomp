# Landing def63_openchest (2026-12-09): the CGlobal_OpenChestScript family moves onto a new header (beh71 nb1)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- New header engine/CGlobal_OpenChestScript.h. It is new, so it had no prior includers.
- 7 rows, in the same form as def63_dig:
  - Alloc 0x00EECEA0 uses CTOR_INLINE.
  - The ctor 0x00EEC7A0 and ??_G 0x00EECED0 become thin rows.
  - The other four rows move onto the header.
- SELF_SYMBOLS: 7. No table lines, no tracker moves.
- Gates: pre PASS; lander 7 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK (2 NEQ debt lines, each
  also NEQ at HEAD); re-witness 2 of 2; post PASS.
- Not in the run: Main 0x00EEC890, on CQuestScriptBase (agent DEBT.tsv).
