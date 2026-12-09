# nfb34 run ip: 0x00C72AF0 off the stand-in GetProcAddress binder

One row, `CAudioSource::InitializeProperties` (0x00C72AF0, self unchanged). Its body now calls
`g_OpenAL.SourceF` through `engine/CSalOpenAL.h` (existing PLAYQUEUE_PASS31 path) instead of the
row-local `CAudioContext::GetProcAddress` stand-in. No header change, no tracker move.

Table: one hand rewitness. The stand-in line `?g_AudioContext@@3UCAudioContext@@A` (0x0143BDB0)
loses this row as its witness and takes 0x00C57460, which still binds it (3 DIR32 relocations,
`evidence/REWITNESS_CHECK.txt`). The line itself stays until the create / release unit is ported.

Ownership: the agent's check printed ACCTB(b12b18) for 0x00C72AF0. Read by the coordinator as a
mention: B's NOTES_00c71e10 / NOTES_00c71e90 and their NAME_FIXES cite the row's `g_AudioContext`
binding; the address is in no acctB row list, not in UNMATCHED_ROWS.tsv and not in B's pool.

Left open: 0x00C880A0 is the last compiled binder of the stand-in outside the create unit (D-NFB32-1).
