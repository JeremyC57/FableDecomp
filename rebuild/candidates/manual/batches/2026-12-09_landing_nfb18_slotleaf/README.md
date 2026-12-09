# Landing nfb18_slotleaf (2026-12-09): 16 SalSw leaf selves take their GameCODA SDK spellings

Agent NFB18 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB18.md`, queue `PRIORITY nfb6`, the SalSw wave), coordinator account A.
Agent README: AGENT_README.md (closing proof of the cut, per-row SDK comparison).

## Rows (16 self respells, same bytes)
- 15 voice vftable slot functions (0x00C3F430 / 440 / 500 / 550 / 560 / 570 / 580 / 590, 0x00C54C00, 0x00C551A0 / B0 / C0, 0x00C59770,
  0x00C597B0, 0x00C5A210) and 0x00C5D010 CSalSwBuffer::MoveFrom move from stand-in names to the GameCODA SDK 2.10 names.
- The cut is closed under one name (R-NFB4-2): no address has a retail code reference or a reloc_bindings line, and every body is a leaf
  (evidence/CUTS.tsv, REFGRAPH.tsv). No B row references them.
- 16 descriptive_names lines (basis `one-source:gamecoda-sdk`); the two style lines at 0x00C59770 / 0x00C5D010 are replaced.

## Headers (add-only)
- engine/CSalSw3DVoice.h: FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES (the six SDK overrides of the 3D voice).
- engine/CSalSwBuffer.h: FABLE_RETAIL_CSALSWBUFFER_MOVEFROM.
- Coordinator ppid at HEAD over both headers: 45 includers, differ_raw 0 (agent's: logs/ppid_agent.txt).

## Landing
- The first landing landed 5 rows and held 11 at the recheck on the test pattern: the 11 rows' catalog PassPattern is `PASS_<addr>`, the
  new tests printed `<addr>_TEST PASS` (the agent graded against its own payload). The 11 tests were changed to print the catalog
  pattern (test-only) and re-landed as record `_nfb18_slotleafb`.
- Gates: pre PASS (both); lander 5 + 11 landed; multi-target 21 -> 21; tracker exactly the 14 expected moves; pk 0 leaf-referenced NEQ;
  re-witness 0 missing pairs; post PASS (both).
