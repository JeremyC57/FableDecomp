# Landing def63_follow (2026-12-09): the CExpression_FollowScript family moves onto a new header (beh71 nb1)

Agent DEF63 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF63.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- New header engine/CExpression_FollowScript.h: NScript::CExpression_FollowScript on CLevelScriptNoMasterBase (Ego_r + FableWin), sizeof 0x44.
  It is new, so there were no prior includers.
- 7 rows, in the same form as def63_steal:
  - Alloc 0x00EEA3E0 defines CTOR_INLINE.
  - The ctor 0x00EE9F50 and ??_G 0x00EEA410 are thin rows that include the Alloc TU.
  - 0x00EE9F70 / 0x00EE9F80 / 0x00EEA010 / 0x00EEA3C0 move onto the header.
- SELF_SYMBOLS: 7. No table lines, no tracker moves.
- Gates: pre PASS; lander 7 landed, 0 held; multi-target 21 -> 21; tracker 0 moves (as expected); pk --leaf OK (2 NEQ debt lines, each
  also NEQ at HEAD); re-witness 2 of 2; post PASS.
- Not in the run: Main 0x00EEA020 and FollowThread 0x00EEA240 (agent DEBT.tsv).
