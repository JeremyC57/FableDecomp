# Tier-1 Alloc factories, round one (2026-12-06, Account A)

Owner: "Start with two agents opus 5.5 high" on the referenced queue's tier 1. Plan, pools, pre-screen, pilot and briefs:
`rebuild/candidates/manual/pending/2026-12-06_alloc_factories/`.

- **Lane:** reused scratchpad `5221bbec-...` (Fable.exe SHA-1 checked; 5-row smoke test PASS).
- **Pilot** 0x0044F644 CInventoryItemDef::Alloc graded RELOCATION_MATCH strict (not landed yet: DEF round two).
- **Split** by factory return type so header sets are disjoint: DEF 219 (`CDefClassBase*`), BEH 311 (state groups, modes, scripts,
  things). Pre-screen from the bytes: all callees landed, no size contradicts a header assert, inlined DEF rows store their own RTTI vtable.
- **Landed:** BEH 50 (`batches/2026-12-06_landing_beh1`, 44 headers, 194 includers PASS), DEF 48 (`batches/2026-12-06_landing_def1`,
  33 headers, 864 includers PASS). Known functions 57,531 / 57,856 -> 57,629 / 57,954; the original catalog stays 49,295 / 49,568
  (`landed_metrics.py` now keeps agent_source `function_partition` out of the original catalog).
- **Held:** 0x004D4E07 (waits on the 0x007ABB30 ctor respell to `AAE`, NAME_FIXES_QUEUE `def1`), 0x0045E7B9 (layout: retail 0x54 vs header 0x58).
- **Findings:** cl compile errors spin under Wine; RELOCATION_MATCH ignores symbol spellings of unbound targets (GOTCHAS).
- **Open for the owner (R1):** both PDBs mark most of these default ctors compiler-generated (DEF: 108 of 126 tailjmp, all 93 inline);
  the rows declare them, as the landed precedents do. The implicit form also matches (x1) but emits ~60 uncompared COMDATs per object, and
  11 landed ctor rows already rely on a header's implicit ctor (R3). Round two does the rows R1 cannot affect first.
