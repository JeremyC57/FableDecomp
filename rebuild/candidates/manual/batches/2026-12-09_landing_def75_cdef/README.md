# Landing def75_cdef (2026-12-09, account A, agent DEF75)

Nine rows (0x005D9630, 0x005D96A0, 0x005D9730, 0x005D9830, 0x005D9870, 0x005D98F0, 0x005D9930, 0x005D9970, 0x005D9C60): the callee 0x005D94B0
`?CacheDef@CTCInventoryItem@@SI_NJ@Z` becomes the two-PDB private static `@@CI_NJ@Z` (one access line in each row-local class). Bytes unchanged.
- Partial: no table change, no tracker move; queue lines 10524 10634 10783 stay partial. The other two wrong binders, 0x005D97F0 and
  0x005D98B0, are held behind T3 nf303 lines (their gated sources are kept in the agent's dir); the SI table line keeps its witness 0x005D97F0.
- Inherited from HEAD: relsym 6 problems.
