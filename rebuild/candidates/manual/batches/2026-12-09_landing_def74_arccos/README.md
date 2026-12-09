# Landing def74_arccos (2026-12-09, account A, agent DEF74)

Six rows, selves unchanged (0x00A22590, 0x00A9EB90, 0x00AA3C50, 0x00AA3390, 0x00AA3560, 0x00B05620): the row-local `g_ArcCosTable` at
0x013CB530 becomes the two-PDB `GFastArcCosTable` (`?GFastArcCosTable@@3PAMA`). Hygiene only: no table change, no tracker move, no queue
line changes state; relsym 6 problems at HEAD -> 0.
- Left on the old spelling: 0x00B03CA0 (held by T3 pickany_d2inlS15). 0x00A22530 and 0x00A4D920 name g_ArcCosTable in comments only.
