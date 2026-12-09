# Landing def63_dig (2026-12-09): the CExpression_DigScript family moves onto a new header (beh71 nb1)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- New header engine/CExpression_DigScript.h (NScript::CExpression_DigScript on CLevelScriptNoMasterBase). It is new, so it had no prior includers.
- 7 rows, in the same form as def63_steal / follow / wait:
  - Alloc 0x00EEAE70 uses CTOR_INLINE.
  - The ctor 0x00EEA790 and ??_G 0x00EEAEA0 become thin rows.
  - 0x00EEA7B0 / 0x00EEADB0 / 0x00EEAE40 / 0x00EEAE50 move onto the header.
- SELF_SYMBOLS: 7. No table lines, no tracker moves.
- Gates: pre PASS; lander 7 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK (2 NEQ debt lines, each
  also NEQ at HEAD); re-witness 2 of 2; post PASS.
- Not in the run: Main 0x00EEA7C0, a row-local class on CQuestScriptBase (agent DEBT.tsv).
