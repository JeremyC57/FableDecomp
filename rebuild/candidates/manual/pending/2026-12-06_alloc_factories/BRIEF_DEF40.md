# Agent DEF40 (2026-12-07): the def lane after DEF39

You replace agent DEF39 (its fw / qa / gn / ie4 / ad / mc landed, `batches/2026-12-07_landing_def39_*`; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF39.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF40`). Workspace
   `$S/w23/agentDEF40` (write only there); worktree `$S/w23/wt_DEF40` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def39_fw/README.md`** (R39-1 to R39-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / FLAGS.tsv (F39-1, F39-2); the DEF38 record `2026-12-07_landing_def38_sa/README.md`.
3. **`$S/w23/agentDEF39/`** (NOTES.md "Findings / recipe", gen/, runs/, x/), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (slotscreen.py, symeq.py, ppid.py, vtmi.py).

## Rules you inherit
As BRIEF_DEF39. Header set: DEF39's (CTCInventoryQuests.h / CTCInventoryMap.h / CTCInventoryWeapons.h included now). CWorld.h and
CThingManager.h stay with the BEH lane: a row that needs an opt-in there goes in HEADER_REQUESTS.tsv. Before editing any other header, check
it is not in BRIEF_BEH48.md's set and say which in NOTES. A narrow port (R37-2 / R38-1 / R39-1) must fail strict headers no new way; say so
per row. A T3 line your run retires goes in T3_PULL.tsv with the exact line; never write a landed address in `0x` form in a proposed T3
line. A relabel.tsv has no header line. A hand line for a (symbol, target) pair the run's TABLE_CHANGES already adds is a duplicate: one
line per pair. Never use pkill. Never propose a table line binding a made-up spelling. Derived `??_E` slot lines are never applied. Never
leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all,
vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. BEH48 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **DEF39's NAME_FIXES first (cheap respells):** 0x00579353 / 0x005F8890 (the two tree `clear()` selves, made-up `?OnKill@@` today, to their
   STLport `?clear@?$_Rb_tree@...` spellings), 0x005C1E30 (`~vector<NInventory::CItem>`), 0x005F9A7D's `__destroy_aux` binder; then
   0x005BFA8E (`?ConfiscateAllItems@CTCInventoryBase@NInventory@@QAEXXZ`, Ego_r + FableWin) and 0x005BFB96, which takes 0x005BFA44's two
   outside binders out of split_fixable.
2. **F39-2 / F38-3 second half:** 0x0057832D's primary vftable without the made-up `?v00@CTCInventoryExperience@@UAEXXZ`; model the ctor so
   the virtual dtor's `??_G` either matches retail 0x0057A28B or stays out of the TU.
3. The primary bases of 0x004E7CC3 / 0x00606D20 (T3 nf308); the full header ports of the narrow rows (R38-1 / R39-1 debt: 0x005EE418,
   0x005F3DC6, 0x005BDC77, 0x005BF4ED, 0x005BFB01, 0x005FAF10, 0x0057832D, 0x005BFA44), cheapest first.
4. Campaign run 4 (0x0047E07F, full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0).
5. 0x0062A180 with 0x0062D3D0 / 0x0062BB70 / 0x0062B8E0 / 0x0062AE50 (DEF27 scope 3): the CWorld opt-ins go in HEADER_REQUESTS.tsv to the
   BEH lane, never edited here.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; a carrier census for every new template or one-PDB self
(DEF39's gen/census.py). No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md,
RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv,
and the landing order. End with a short report.
