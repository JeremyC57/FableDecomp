# Landing nfb19_bufdef (2026-12-09): the four CSalSwBuffer definers take their SDK spellings, with their eight binders

Agent NFB19 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB19.md`, queue `PRIORITY nfb6`, the SalSw wave), coordinator account A.
Agent README: AGENT_README.md (closing proof of the cut).

- Definers (4): 0x00C5CF00 Add, 0x00C5CF20 Remove, 0x00C5CFD0 ZeroChannel, 0x00C5CEA0 Invalidate move from the CAudioRingBuffer stand-ins
  to the GameCODA SDK CSalSwBuffer spellings (bodies byte-identical to the SDK); their style descriptive lines are replaced by
  `one-source:gamecoda-sdk` lines.
- Binders (8, selves unchanged): 0x00C54F30, 0x00C5A250, 0x00C5A2A0, 0x00C5A5B0, 0x00C5AF50, 0x00C5B030, 0x00C5B0F0, 0x00C5B480; same .text
  as HEAD, only the definer externals change.
- Table: 4 lines respelt (delete + add, same targets); every witness is a row of the run. The cut is closed under one name (R-NFB4-2): NFB18's
  bufdef + queue group splits into three disjoint closed cuts (bufdef, queue, setplay).
- 0x00C5CEA0's test prints its catalog PassPattern `INIT_B_OK`.
- Gates: pre PASS; lander 12 landed; multi-target 21 -> 21; tracker 0 moves; pk 0 NEQ; re-witness 13 of 13 table lines; post PASS.
