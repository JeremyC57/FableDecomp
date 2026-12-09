# DEF76 hand-back (2026-12-09, account A)

Agent DEF76 (wt_T1B2, brief `pending/2026-12-06_alloc_factories/BRIEF_DEF76.md`) finished: the tracker patch (variant A, landed as a `tools:`
commit) and six runs, 33 rows: dm (4), wm (2), to1 (7), to2 (8), to3 (7), to4 (5); batches `2026-12-09_landing_def76_*`.
0x01436E8C reached agree_pdb; queue lines 9903 and 12521 closed. Files here: AGENT_NOTES.md, AGENT_HELD / DEBT / FLAGS / NAME_FIXES /
RULINGS_NEEDED.tsv, `tmap_keep/` (the three respelled TransferMap sources, graded RELOCATION_MATCH but never gated as a run).

## Rulings (coordinator)
- RN76-1: (a). The two binders inside 0x00B86A10 may be respelled onto their PDB names (0x01436E1C `NEngineInternal::GPDisplayManager`,
  0x009BF5E0 `CDisplayManager::CopyBackBufferToTexture`): the target names are proven whatever the row turns out to be. The row's own self,
  class and file stay flagged as mis-identified until it is re-identified; DEF77 tries that first and does both in one run if it succeeds.
- RN76-2: tracker variant B stays with the owner (list in `pending/2026-12-09_def75_held`).
- RN76-3: (b). The land_check hold on 0x00475026 is a gate and is not waived. DEF77 ports the T3 nf291 lines (0x0043151D / 0x004314C8) first
  if they are in A's lane; the TransferMap trio, the nf303 pull and the 0x009E2560 self respell follow.

## Held / open
- 0x00463334, 0x00475026, 0x0047550F (behind nf291); 0x009E2560 self row (T3 nf303); 0x00B86A10; carried 0x005D97F0, 0x005D98B0, B's 0x00B53F60.
- Not started: 0x009F0240 / 0x009F02C0, 0x009F0E30 / 0x009F0D90, the 0x0070A570 re-port, CTCFineDialogue.
- Flags worth keeping: engine/CDisplayManager.h declares a global-scope `GPDisplayManager` (0x013B8390) distinct from
  `NEngineInternal::GPDisplayManager` (0x01436E1C); linked tests break on a callee respell and ship with the run; grep censuses were wrong in
  both directions (use the agent's census3.py).
