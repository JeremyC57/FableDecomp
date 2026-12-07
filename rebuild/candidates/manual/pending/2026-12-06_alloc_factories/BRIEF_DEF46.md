# Agent DEF46 (2026-12-07): the def lane after DEF45

You replace agent DEF45 (its sv / ic / mc / al landed, `batches/2026-12-07_landing_def45_*`; sd held by R45-1; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF45.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF46`). Workspace
   `$S/w23/agentDEF46` (write only there); worktree `$S/w23/wt_DEF46` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def45_sv/README.md`** (R45-1 to R45-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / FLAGS.tsv / HEADER_REQUESTS.tsv; the DEF44 record `2026-12-07_landing_def44_da/README.md`.
3. **`$S/w23/agentDEF45/`** (NOTES.md, gen/, runs/sd, the held run), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF45. R41-1 as applied at landings def41 / def45: a respell may not turn a pick-any copy that another landed object carries (NOADDR at
HEAD) into a NEQ copy at the new table address, even when that object already has other NEQ copies; fix that object's TU first. No run may make
any pair of landed objects newly fail a VC7.1 link (R52-1; GOTCHAS). Header set: DEF45's. CWorld.h and CThingManager.h stay with the BEH lane.
Before editing any other header, check it is not in BRIEF_BEH53.md's set and say which in NOTES. land_check has no T3PORT / release switch:
give the exact T3 line to retire (T3_PULL.tsv, no header line) or a re-key as old / new line files; never hand back a run that passes only
with a patched land_check or a patched gate tool (a simulation copy is evidence, not the gate). Never use pkill. Never leave a background job
running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. BEH53 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **sd's blockers (R45-1):** the four CVertexGroupBlock-family objects 0x00A96DA0 / 0x00AD9F10 / 0x00AD94F0 / 0x00ADD020 carry pick-any
   `map<unsigned long,long>` tree copies (dtor, `clear`, `_M_erase`) that read NEQ; fix their TUs so the copies match retail, then re-gate DEF45's
   sd (0x005CD2FE `~CTCInventoryStats`, nf303 line 709; 0x004518E1) with both T3 lines in T3_PULL, and the ctor 0x005CD2A6 if cheap (R45-4).
2. **0x005BF77D (nf303 line 851):** DEF45's probe reached 129 of retail's 123 instructions; the CDefPointer release form (no null store) needs PDB
   evidence before any header change (its HEADER_REQUESTS line). Find it, or say why it cannot be found.
3. **R45-3 evidence (no port yet):** 0x005F9BB2 is an identical-code-folded body (self `??4CTavernTableDef@@`) that 0x005F3DC6 calls as
   CTCInventoryAbilities' operator=. List every PDB name for that address and every landed binder of it, and propose (RULINGS_NEEDED) which single
   name the address should carry; the coordinator rules before 0x005F3DC6 is ported.
4. DEF45's NAME_FIXES (0x005C2086, 0x005C2D16, 0x005BF97D, 0x00898840, 0x00895A10, 0x005C2831); the full header ports of the narrow 0x005CDCCB /
   0x005CD074 and the older narrow rows; F42-1 / F42-2; nf308; campaign runs 4-5; 0x0062A180 + the CWorld rows; 0x0057A28B.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (stock vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; the R41-1 census. No git; write only under `$A`; kill only
your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves, header line), and the landing order. End with a short
report.
