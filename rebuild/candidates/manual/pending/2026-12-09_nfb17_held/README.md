# NFB17 held work (2026-12-09)

Agent NFB17 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB17.md`), coordinator account A. Agent files: AGENT_*.
- Landed (5 records, 23 rows): `batches/2026-12-09_landing_nfb17_{longfind2,longfind2b,setdtor,sndsys,less}`.
- Ruled: R-NFB17-1 (~CSoundEventManager is non-virtual in retail), built as sndsys.
- Held: 0x00519F50 (the second set<long> destructor copy): no provable name; keeps the made-up self, now at one address (D-NFB17-3).
- Debt (queued as PRIORITY nfb21): D-NFB17-1, the 14 long-key find binders left (local models; census in longfind2's evidence/CENSUS.tsv);
  D-NFB17-2, the CCrimeSet members onto std::set<long> (F-NFB16-5, not examined).
- Flags: F-NFB17-1, 0x00C10B30 is slot 0 of ??_7CSoundEventManager with a wrong made-up self (queued as PRIORITY nfb20); F-NFB17-2, the
  local CSoundEventManager / CSoundSystem models left in 0x00C13470 / 0x00C11D00 / 0x00C09380 (with nfb20).
