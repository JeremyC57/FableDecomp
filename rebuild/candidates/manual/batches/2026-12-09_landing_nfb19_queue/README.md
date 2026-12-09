# Landing nfb19_queue (2026-12-09): the CCodaBufferQueue definers take their SDK spellings, with their binders

Agent NFB19 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB19.md`, queue `PRIORITY nfb6`, the SalSw wave), coordinator account A.
Agent README: AGENT_README.md (closing proof of the cut).

- Definers (3): 0x00C44320 Advance, 0x00C35D10 GetPlayBuffer, 0x00C432F0 QueueCallback -> GameCODA SDK selves (descriptive lines
  `one-source:gamecoda-sdk`; two replace style lines). Binders (3, selves unchanged): 0x00C5B300, 0x00C73050, 0x00C43A10.
- Header: engine/CCodaBufferQueue.h add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_GETPLAYBUFFER; coordinator ppid at HEAD: 6 includers + 1
  header level, differ_raw 0.
- Table: 3 lines respelt (delete + add, same targets), every witness in the run.
- Held: 0x00C44270 RemoveBuffer and its caller 0x00C35A10 (R-NFB19-1, ruled below in the wave README).
- Gates: pre PASS; lander 6 landed; multi-target 21 -> 21; tracker exactly the 1 expected move (0x00C35D10 split_unknown -> agree_descriptive);
  pk 0 NEQ; re-witness 6 of 6; post PASS.
