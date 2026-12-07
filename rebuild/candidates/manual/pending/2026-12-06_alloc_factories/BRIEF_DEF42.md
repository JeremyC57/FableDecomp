# Agent DEF42 (2026-12-07): the def lane after DEF41

You replace agent DEF41 (its ia / va / vb landed, `batches/2026-12-07_landing_def41_*`; vg held by R41-1; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF41.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF42`). Workspace
   `$S/w23/agentDEF42` (write only there); worktree `$S/w23/wt_DEF42` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def41_ia/README.md`** (R41-1, the open list) and its AGENT_NOTES.md / HELD.tsv /
   NAME_FIXES.tsv / FLAGS.tsv (F41-1, F41-2); the DEF40 record `2026-12-07_landing_def40_cl/README.md` (F40-1).
3. **`$S/w23/agentDEF41/`** (NOTES.md, gen/, runs/vg, the held run), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF41. Header set: DEF41's, including stlport/fable_containers.h. CWorld.h and CThingManager.h stay with the BEH lane. Before editing
any other header, check it is not in BRIEF_BEH50.md's set and say which in NOTES. land_check has no T3PORT / release switch: give the exact
T3 line to retire (T3_PULL.tsv, no header line) or ask for a re-key; never hand back a run that passes only with a patched land_check. A run
must not make any other landed row's object newly NEQ (R41-1): census every new or respelt self, and fix the carrier's TU in the same run or
an earlier one. A narrow port must fail strict headers no new way. Never write a landed address in `0x` form in a proposed T3 line. A
relabel.tsv has no header line. One table line per (symbol, target); never a line that makes a symbol multi-target or gives an address a
second spelling. Never use pkill. Never propose a table line binding a made-up spelling. Derived `??_E` slot lines are never applied. Never
leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all,
vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. BEH50 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The BEH lane's header request (queue `PRIORITY def42`):** STLport 4.6 `_function_base.h` one-argument `mem_fun1_t` / `mem_fun` and
   `binder2nd` / `bind2nd` as add-only per-TU opt-ins in stlport/fable_containers.h, for 0x00525CD0 CThingManager::OnLevelsUnload
   (`batches/2026-12-07_landing_beh49_uWH/HEADER_REQUESTS.tsv`). Prove it with hdrcheck2 and the includer compare. Port no BEH row; say in
   NOTES which macro the BEH lane should define.
2. **0x005BF9E3's TU (F40-1 / F41-1 / F41-2):** its object defines pick-any `~vector<NInventory::CItem>`, `DeleteData` and `??_G` copies that
   read NEQ (or would once vg lands). Fix the TU (and 0x005C29CE / 0x00621A20's) so the copies match retail, then re-gate DEF41's vg. nf303
   (keyed at 0x005C1F03) is re-keyed only once vg can land without a new NEQ; propose the new key in RULINGS_NEEDED.
3. The five `??1CItemVector` emitters (0x005BFAC6 / 0x005BFC90 / 0x005BF77D / 0x005C99BE / 0x005C00A0), 0x005BFA69's stand-in self first; the
   other DEF41 NAME_FIXES (0x005F3DC6's binder, 0x005C1F1F, 0x005C18C6 nf409, 0x005C132C, 0x005C10CC).
4. The nf308 primary bases; the narrow rows' full header ports; campaign runs 4-5; 0x0062A180 + the CWorld rows (HEADER_REQUESTS to BEH).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; a carrier census for every new template or one-PDB self.
No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv,
HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves, header line), and
the landing order. End with a short report.
