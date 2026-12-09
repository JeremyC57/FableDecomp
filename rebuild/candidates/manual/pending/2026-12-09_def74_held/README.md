# DEF74 hand-back (2026-12-09, account A, naming queue)

Six runs, 28 rows, all landed: `batches/2026-12-09_landing_def74_{glob1,vscr,sdef,tin,arccos,smem}`. Ten data / callee addresses moved
split_fixable -> agree_pdb; 22 naming-queue lines closed. Agent files: AGENT_NOTES.md, AGENT_HELD / DEBT / FLAGS / NAME_FIXES / RULINGS_NEEDED.

Rulings (coordinator):
- RN74-1 (0x013B7D70 GRenderFrame vs GWorldFrame): (a) a research run for the successor: read the PDB data addresses of both names and the
  retail users, then respell the losing binders.
- RN74-2 (0x01436E24 GPEnvironmentDef): (a) A respells its seven binders with a witness move; B's 0x00B53F60 keeps its spelling until B
  respells it (asked in the coordination log). A does not edit B's row.
- T3 nf303 0x009F7250 was stale (the table holds only `?ClearAllQueries@CVsyncCallbackTimer@@AAEXXZ 009f7250 009f73a0`): line removed.
- tin: the pk gate was waived at landing (reason in the batch README).

Follow-ups for the successor (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF75.md`): queue lines 671 / 5192 / 5213 / 7484 still read
partial after tin (cause unverified); lines 2404 / 6379 / 6560 are superseded by the PDB type of pGlobalScriptDef; 0x00B03CA0 keeps
g_ArcCosTable behind T3 pickany_d2inlS15; the stale NF215 claim on 0x00EE2A80; row file 0x00B86A10 is a mis-identified stand-in;
0x009A60D0 keeps two made-up globals.
