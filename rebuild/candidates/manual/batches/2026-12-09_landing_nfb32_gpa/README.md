# Landing nfb32_gpa (2026-12-09, account A, agent NFB32)

One self-only row: 0x00C4D740 `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z` -> `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z` (basis
`one-source:gamecoda-sdk`: the SDK 2.10 COMDAT, 78 / 78 bytes, 0 structural differences). No header change (B's engine/CSalOpenAL.h already
declares the member), no table change, no tracker move.
- Debt D-NFB32-1: the address keeps two tabled spellings (the SDK one, witness 0x00C71870; the stand-in, witness 0x00C4D960) until the
  unported callers move.
- Ownership: B's batch acctB_b12b18 mentions this address in notes and name-fix files for its rows 0x00C71E10 / 0x00C71E90 only; the row is
  not unmatched, not in B's pool, and was landed in 2026-10. Checked by the agent and again by the coordinator.
- The row comment's size is corrected from 76 to 78 bytes (catalog and SDK).
