# Agent DEF43 (2026-12-07): the def lane after DEF42

You replace agent DEF42 (its hb / tc / tq / vg landed, `batches/2026-12-07_landing_def42_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF42.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF43`). Workspace
   `$S/w23/agentDEF43` (write only there); worktree `$S/w23/wt_DEF43` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def42_tc/README.md`** (R42-1, the open list) and its AGENT_NOTES.md / HELD.tsv
   (the `??1CItemVector` callee chain) / FLAGS.tsv (F42-1, F42-2); the DEF41 record `2026-12-07_landing_def41_ia/README.md`.
3. **`$S/w23/agentDEF42/`** (NOTES.md, gen/ incl. the census tooling), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF42 (R41-1 included: no run may make another landed row's object newly NEQ; census every new or respelt self). Header set:
DEF42's. CWorld.h and CThingManager.h stay with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH50.md's (or
BRIEF_BEH51.md's, if present) set and say which in NOTES. land_check has no T3PORT / release switch: give the exact T3 line to retire
(T3_PULL.tsv, no header line) or a re-key as old/new line files; never hand back a run that passes only with a patched land_check. Never use
pkill. Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile,
hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. BEH50 / BEH51 run at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The `??1CItemVector` emitters (T3 nf303, now keyed at 0x005BFAC6):** the closed chain DEF42 mapped, bottom up: 0x005C2996 push_back,
   0x005BF9B5, 0x005BFA69 (PDB self is protected const, `IBE`), then 0x005BFAC6 / 0x005BFC90; then 0x005BF77D / 0x005C99BE / 0x005C00A0 (keyed
   by nf317 / nf321, nf303's own line, nf307 via 0x005BF482: give each line's T3_PULL or re-key). nf303 retires with the last emitter.
2. DEF41's other NAME_FIXES: 0x005F3DC6's `??4CAbilityEntryVector` binder, 0x005C1F1F, 0x005C18C6 (nf409), 0x005C132C, 0x005C10CC; the
   pre-existing NEQ copies F42-1 (0x00621A20, five) and F42-2 (0x005C1ECC ReleaseData<CPerItemData>) where cheap.
3. The nf308 primary bases; the narrow rows' full header ports (0x005EE418, 0x005F3DC6, 0x005BDC77, 0x005BF4ED, 0x005BFB01, 0x005FAF10,
   0x0057832D, 0x005BFA44); campaign runs 4-5; 0x0062A180 + the CWorld rows (HEADER_REQUESTS to BEH); 0x0057A28B (R40-3).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; the R41-1 census. No git; write only under `$A`; kill
only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves, header line), and the landing order. End with a
short report.
