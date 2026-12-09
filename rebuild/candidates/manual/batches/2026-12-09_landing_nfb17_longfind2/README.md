# Landing nfb17_longfind2 (2026-12-09): six long-key find binders call the STLport member-template finds

Agent NFB17 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB17.md`, queue `PRIORITY nfb17`, D-NFB16-4), coordinator account A.
Agent README: AGENT_README.md.

## Rows (6 binder ports, selves unchanged)
- 0x00801920, 0x0055F3B0, 0x007735D0, 0x00773790, 0x008028D0, 0x00802B60 now call the member-template `??$find@...` spellings that
  `batches/2026-12-08_landing_nfb16_longfind1` gave the selves 0x008014F0 / 0x00566F50 / 0x00701FC0 / 0x007F9830 (existing stlport opt-ins only).
- The census (evidence/CENSUS.tsv, 383 objects) found no other landed object that references the non-template spellings, so their four table
  lines are respelt (delete + add, same targets). Tracker: 0x00566F50 split_unknown -> agree_std.
- 0x008028D0 / 0x00802B60 were held at the first landing recheck because the run's RESULTS carried the full build-path `?A0x` hash; they were
  re-landed alone with the `?A0x` prefix (record `_nfb17_longfind2b`, GOTCHAS beh40 / beh55), together with the ETargetingType table line.

## Gates (coordinator, session_kit)
- pre PASS (both); lander 4 + 2 landed; multi-target 21 -> 21; tracker exactly the 1 expected move.
- pk --leaf: 0 leaf-referenced NEQ (3 NEQ debt lines, each also NEQ in HEAD's object). Re-witness: 14 of 14 and 4 of 4 table lines reproduced. post PASS.
