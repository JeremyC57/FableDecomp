# B12A landing, 2026-12-08 (Account B): 0x0082AFA0 CMiniMapDisplay::InitialiseRegionExitMarkers

The row was matched in B12A run 2 (park50 continuation source, stock headers, `/Gr`). It was held for one RELOC_CONFLICT: find<long> was bound
both at 0x00616580 and, through landed 0x00B2D9F0, at 0x00B2EB20 (BLOCKED_was_0082afa0.md).

**Unblocked by A's naming work.**
- NFB1 setfind respelled 0x00B2EB20 as find<unsigned long> (`??$find@K@...`), so find<long> has one target.
- NFB15 q592 (the Q59-2 port) respelled 0x00616580's self to the STLport const find<long>, the spelling this row binds.

**Result, regraded on today's HEAD.**
- RELOCATION_MATCH under strict headers, with no WARN. The test passes (park50's 128-case fixture).
- Pick-any on the lander's object: pk_all 35 EQ, 10 EQ_AMBIG, 121 NOADDR, 0 NEQ; pass26 pickany_vs_retail 32 EQ.
- No header changes.
