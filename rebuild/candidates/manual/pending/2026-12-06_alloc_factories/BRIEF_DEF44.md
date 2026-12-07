# Agent DEF44 (2026-12-07): the def lane after DEF43

You replace agent DEF43 (its ca / cb / cd / cw landed, `batches/2026-12-07_landing_def43_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF43.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF44`). Workspace
   `$S/w23/agentDEF44` (write only there); worktree `$S/w23/wt_DEF44` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def43_ca/README.md`** (R43-1 to R43-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / FLAGS.tsv (F43-1); the DEF42 record `2026-12-07_landing_def42_tc/README.md`.
3. **`$S/w23/agentDEF43/`** (NOTES.md, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF43 (R41-1 included; a changed already-NEQ copy goes in RULINGS_NEEDED, R42-2). Header set: DEF43's (engine/CCategory.h
included). CWorld.h and CThingManager.h stay with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH51.md's set and
say which in NOTES. land_check has no T3PORT / release switch: give the exact T3 line to retire (T3_PULL.tsv, no header line) or a re-key as
old / new line files; never hand back a run that passes only with a patched land_check. Never use pkill. Never leave a background job running
when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. BEH51 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **nf303's last work (both lines now keyed at 0x005C00A0):** 0x005C00A0 `~CTCInventoryBase` (full base dtor with its vftable; vtmi.py) and
   0x005BF77D (it defines a same-named inline copy of `??1CItemVector`; it does not reference it). Pull both nf303 lines with the last.
2. **The CItem vector chain DEF43 mapped:** 0x005C0932's global-CItem self first, then 0x005C140E (copy ctor), 0x005C2013, 0x005C10CC,
   0x005C132C, 0x005C1474 (reserve needs a body opt-in in fable_containers.h; settle 0x005C1474's name from template structure if no PDB has
   it, with a DESCRIPTIVE_NAMES line only if it is not a plain std:: spelling).
3. DEF43's NAME_FIXES binders (0x00898840, 0x00895A10, 0x005BF97D, 0x005BFB01, 0x005C2831); 0x005F3DC6's `??4CAbilityEntryVector` binder;
   F42-1 / F42-2 where cheap.
4. The nf308 primary bases; the narrow rows' full header ports; campaign runs 4-5; 0x0062A180 + the CWorld rows (HEADER_REQUESTS to BEH);
   0x0057A28B (R40-3).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; the R41-1 census. No git; write only under `$A`; kill
only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves, header line), and the landing order. End with a
short report.
