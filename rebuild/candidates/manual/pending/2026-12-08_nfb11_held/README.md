# NFB11 held work (2026-12-08)

Agent NFB11 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB11.md`). Six runs, 19 rows, landed:
- shape, ambcube, tree6140, b12a12, b12b13, b12b13b (`batches/2026-12-08_landing_nfb11_*`).

Its root files are here as AGENT_*.tsv / AGENT_NOTES.md. Drafts are in `drafts/`.

## Rulings (coordinator)
- **R-NFB11-1:** 0x00C36430's class stays until evidence.
- **R-NFB11-2:** T3 nf303 was released for 0x00512210 / 0x00512260's self respells. The binder debt stays (D-NFB11-2).
- **R-NFB11-3:** b12b13 / b12b13b were accepted as binder-only ports.
  - Strict stays HEADER_POLICY, exactly as at HEAD.
  - The header reconciliation is its own unit: 0x00B428E0's local CEngineWorldMap is +0x3C / +0x228, while engine/CEngineWorldMap.h is +0x30 / +0x1B0 (F-NFB11-6).

## Open (queue `PRIORITY nfb12`)
1. **Account B's leftovers.** These come first: naming that blocks B is a priority.
   - **acctB_b12b13 line 2:** 0x00A25530's DisplayProgress binder swap passes non-strict (draft `drafts/00a25530`). T3 access1 / access2 / nf317 /
     nf321 hold that row, and its own QBE self respell waits on nf314.
   - **acctB_b12b13 line 3:** the sort family unit 0x008298F0 / 0x008297F0 / 0x008296F0 / 0x00829950. It covers the STLport sort respell, the two
     made-up SElement12 callee selves, and the CVectorMap::Update binder.
   - **acctB_b12b13 line 4:** the vector<long>::operator= binders 0x00517200 / 0x004EC174.
   - **acctB_b12b11 leftovers:**
     - 0x00762E10: one attempt, 300 v 311 bytes; draft `drafts/00762e10`. Its self also needs the C3DVector respell (NAME_FIXES).
     - 0x00762AB0: not attempted.
2. **Debt and flags:**
   - D-NFB11-1: AddNewShape / CPointVector / CreateShape / erase two spellings.
   - D-NFB11-2: the 0x006C0FD0 / 0x00892E30 binder ports.
   - F-NFB11-1: EShape enumerators SHAPE_CLOSED / SHAPE_LINE in 0x007624E0.
   - F-NFB11-4: 0x00C36340, two names.
   - F-NFB11-5: 0x00AD3720 binders.
3. **Not started from NFB11's brief:**
   - fillnav (F60-4, 11 rows);
   - def58it (iterator selves 0x004293DB..0x005CBF58, distance selves 0x0042A8BD / 0x004753B1);
   - nfb9b (the four CSymbolMap dtor binders).
