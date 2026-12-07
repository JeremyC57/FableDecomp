# Agent DEF45 (2026-12-07): the def lane after DEF44

You replace agent DEF44 (its da / vb / vr / cf / vc landed, `batches/2026-12-07_landing_def44_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF44.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF45`). Workspace
   `$S/w23/agentDEF45` (write only there); worktree `$S/w23/wt_DEF45` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def44_da/README.md`** (R44-1, the open list) and its AGENT_NOTES.md / HELD.tsv /
   NAME_FIXES.tsv / FLAGS.tsv (F44-1); the DEF43 record `2026-12-07_landing_def43_ca/README.md`.
3. **`$S/w23/agentDEF44/`** (NOTES.md, gen/, held/005bf77d/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF44 (R41-1 included; a changed already-NEQ copy goes in RULINGS_NEEDED, R42-2). Header set: DEF44's. CWorld.h and CThingManager.h
stay with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH52.md's set and say which in NOTES. land_check has no
T3PORT / release switch: give the exact T3 line to retire (T3_PULL.tsv, no header line) or a re-key as old / new line files; never hand back a
run that passes only with a patched land_check. Never use pkill. Never leave a background job running when you hand back. Evidence files hold
address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
BEH52 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **nf303's two lines (R44-1):** 0x005BF77D (line 851; DEF44's two attempts are 138 vs 123 instructions with NEQ `HasTC` / `LowerBound`
   copies, F44-1) and 0x005CD2FE `~CTCInventoryStats` (line 709, the last witness of `??1CTCInventoryBase_Retail@@`). Pull each line with its row.
2. **DEF44's NAME_FIXES:** 0x005C2086, 0x005BF97D, 0x005C2C42, 0x005C2D16, 0x005C0436; DEF43's binders 0x00898840 / 0x00895A10 / 0x005C2831;
   0x005F3DC6's binder; F42-1 / F42-2 where cheap.
3. The nf308 primary bases; the narrow rows' full header ports (0x005EE418, 0x005F3DC6, 0x005BDC77, 0x005BF4ED, 0x005FAF10, 0x0057832D,
   0x005BFA44); campaign runs 4-5; 0x0062A180 + the CWorld rows (HEADER_REQUESTS to BEH); 0x0057A28B (R40-3).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; the R41-1 census. No git; write only under `$A`; kill
only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves, header line), and the landing order. End with a
short report.
