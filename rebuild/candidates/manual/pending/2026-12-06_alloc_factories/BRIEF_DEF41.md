# Agent DEF41 (2026-12-07): the def lane after DEF40

You replace agent DEF40 (its cl / ci / cp / ie5 / vi landed, `batches/2026-12-07_landing_def40_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF40.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF41`). Workspace
   `$S/w23/agentDEF41` (write only there); worktree `$S/w23/wt_DEF41` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def40_cl/README.md`** (R40-1 to R40-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / FLAGS.tsv (F40-1); the DEF39 record `2026-12-07_landing_def39_fw/README.md`.
3. **`$S/w23/agentDEF40/`** (NOTES.md, gen/, x/ incl. the 0x0057A28B probe x/p2), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (slotscreen.py, symeq.py, ppid.py, vtmi.py).

## Rules you inherit
As BRIEF_DEF40. Header set: DEF40's. CWorld.h and CThingManager.h stay with the BEH lane: a row that needs an opt-in there goes in
HEADER_REQUESTS.tsv. Before editing any other header, check it is not in BRIEF_BEH49.md's set and say which in NOTES. land_check has no
T3PORT / release switch: a row keyed in T3_PORT_QUEUE is held; give the exact line to retire (T3_PULL.tsv) or ask for a re-key
(RULINGS_NEEDED). T3 nf303's ~vector<NInventory::CItem> line is now keyed at 0x005C1F03 (R40-2): it retires when that binder row, the
CTCMapwho OnDie binder row and the five `??1CItemVector` emitters are ported. A narrow port must fail strict headers no new way; say so per
row. Never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line. One table line per (symbol, target);
never a line that makes a symbol multi-target or gives an address a second spelling. Never use pkill. Never propose a table line binding a
made-up spelling. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back. Evidence files hold
address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
BEH49 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **DEF40's NAME_FIXES:** the operator= port of 0x005C1F42 (with 0x006255B0's call), which lets 0x005BFB96 drop its R40-1 stand-in; 0x005FA1BA
   with the 0x005FA018 `__destroy_aux` binder in one run; nf303's ~vector binders (0x005C1F03, the CTCMapwho OnDie row, the five
   `??1CItemVector` emitters; T3_PULL the line with the last).
2. The primary bases of 0x004E7CC3 / 0x00606D20 (T3 nf308); the full header ports of the narrow rows (R38-1 / R39-1 / R40-4 debt: 0x005EE418,
   0x005F3DC6, 0x005BDC77, 0x005BF4ED, 0x005BFB01, 0x005FAF10, 0x0057832D (12 of its 91 primary slot owners need respelling first),
   0x005BFA44), cheapest first.
3. Campaign run 4 (0x0047E07F) and run 5 (0x0056BE00 / 0x00625ED0).
4. 0x0062A180 with 0x0062D3D0 / 0x0062BB70 / 0x0062B8E0 / 0x0062AE50 (the CWorld opt-ins via HEADER_REQUESTS).
5. 0x0057A28B (R40-3) stays held unless you find a form with no made-up ctor spelling and no COMDAT collision; say what you tried.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; a carrier census for every new template or one-PDB self.
No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv,
HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves, with a header line),
and the landing order. End with a short report.
