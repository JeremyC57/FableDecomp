# DEF71 hand-back (2026-12-09, account A)

Seven runs handed back. Landed: `batches/2026-12-09_landing_def71_{nymph,ctex,sbdir,lhhttp,lhopen,stlsel}` (12 rows).
Held by the coordinator: run **lstpb** (0x007C5080, list push_back self `U?$allocator` -> `V?$allocator`, one PDB): graded and gated, but
land_check pre stops on B's open T3 line `acctB_b13b1 0x007C5080` (the pick-any debt of B's row 0x007C5110) and the run resolves only the name
half. Asked of B in COORDINATION_LOG (2026-12-09); the run's sources and tables are in `lstpb/` (no objects).

Rulings (coordinator):
- RN71-1 = (b): lhopen lands; the second binder 0x0055F710 (`batches/2026-11-20_landing_p25_0055f710`) is left alone, asked of B in the log.
- RN71-2: 0x00638540 Init stays held behind T3 def60_bq409 (its only binder 0x00507C30).
- RN71-3: the GetSaveDir binders 0x00561980 / 0x005621B0 stay under T3 nf373 (owner question).

Open after DEF71: AGENT_DEBT.tsv (model ports, the full re-port of 0x0070A570, T3 debts whose differing copies B's rows emit), AGENT_FLAGS.tsv
(five rows with self `@OnDie@4`; a duplicate SetConnectionDetails line in reloc_bindings.tsv; a stale comment in engine/LHHttp2.h).
Successor brief: `pending/2026-12-06_alloc_factories/BRIEF_DEF72.md`.
