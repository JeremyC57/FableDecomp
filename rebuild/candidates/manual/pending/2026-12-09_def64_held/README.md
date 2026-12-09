# DEF64 hand-back (2026-12-09): nfb21 part done, beh71 rest not started

Agent DEF64 (`pending/2026-12-06_alloc_factories/BRIEF_DEF64.md`) ran out of context after four runs. This folder is the resume point for agent DEF65.

- Landed: `batches/2026-12-09_landing_def64_{lf3a,lf3b,lf3c,crime1}` (13 rows; two self respells: 0x006E5660, 0x00638D70).
- Left, in AGENT_DEBT.tsv (D-DEF64-1 to -8):
  - D-NFB17-1: 0x00698840 (held on T3 nf300), 0x0055FC90 and 0x0070A570 (full re-ports, T3 nf311 lines).
  - D-NFB17-2: 0x00639590 / 0x0065C146, 0x0065C2D0 / 0x0065CE56, and the out-of-run made-up lines at 00512da0 / 00639590 / 00638ee0.
  - 0x00519F50: not examined.
  - Scope 2 (PRIORITY beh71 rest): the CModeHoverBase rows, the script Mains, WatchForHeroDeath 0x00EE8FE0, 0x008E3720, beh66..beh60.
- Flags (AGENT_FLAGS.tsv): F-DEF64-1 0x0052E230 has no row and no self line (bound as the STLport tree `insert_unique`); F-DEF64-2 0x0042A34E
  still has several stand-in `_Rebalance_for_erase` spellings; F-DEF64-5 accepted as debt (crime1 README).
- No ruling needed. Agent work dir (read only, scratch): `$S/w23/agentDEF64` (tools, NOTES).
