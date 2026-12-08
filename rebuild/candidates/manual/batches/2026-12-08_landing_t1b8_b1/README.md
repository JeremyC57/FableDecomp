# Landing t1b8 b1 (2026-12-08): 0x00CFF110 NScript::CQ_AwakeningTheOracleScript::WatchForAliveTablets (new tier-1b row)

Agent T1B8 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B8.md`), coordinator account A. One new row, 2180 B. Coordinator grade
(batch_template, STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH PASS, test PASS (`00cff110_TEST PASS`), objcheck9 0 bad of 1, no vland warning.
No header changed, 0 reloc_bindings lines, 0 tracker moves (0x00CFF110 was already agree_pdb as a bound target). No account-B address is touched.
Agent files: AGENT_README.md, AGENT_NOTES.md, AGENT_FLAGS.tsv, AGENT_DEBT.tsv; the shapes it tried are in logs/probes_RESULTS.tsv.

- Form: plain C++, no inline device. The inner loops use the generated-script FOR form `if (false) {} else for (...)` (as landed 0x00D20A40). That
  puts the per-site ~CScriptThing split where retail has it: 2180 B, against 2418 B with a plain `for`. GOTCHAS line added (F8-2).
- Pick-any (F8-1, the 2026-11-21 case): one NEQ copy, `??4CScriptThing@@QAEAAV0@ABV0@@Z` (25 v 74 at 0x008AB980). The leaf does not reference
  it and it is bound at HEAD, so it lands as debt. Booked as T3 line `t1b8_b1 0x008AB980` (same debt as the nf331 family's lines).
- DEBT (AGENT_DEBT.tsv): descriptive local names; two statements inferred from the bytes (the `count` local, the no-tablets `{ check; break; }`).
- F8-3 (coordinator): 0x00DFCC10 CQ_TraderConflictGoodScript::WatchForTradersFreed is an unattempted row that T1B7's order list left out by
  mistake. It stays in the queue (`PRIORITY t1b9`).
- Next: 0x00DD03D0 (a cut-scene row; T1B8's survey is in AGENT_NOTES.md; it needs T1B7's pick-any proof kit), then the rest of the list.
