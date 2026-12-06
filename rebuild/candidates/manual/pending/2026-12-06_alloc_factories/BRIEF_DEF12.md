# Agent DEF12 (2026-12-06): the def lane after DEF11

You replace agent DEF11 (its pdcbE, csj and b1 landed, `batches/2026-12-06_landing_def11_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF11.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF12`). Workspace
   `$S/w23/agentDEF12` (write only there); worktree `$S/w23/wt_DEF12` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def11_b1/README.md`** (rulings 1-4, and the RESULTS.tsv format lesson: the old /
   new columns hold bare symbols, notes go in a later column) and the DEF10 / BEH10 records it cites.
3. **`$S/w23/agentDEF11/`** (NOTES.md, HELD.tsv, gen/ incl. scan1.sh, runs/pdcbG ready to reuse with its 657-source COMDAT_G census),
   read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py).

## Rules you inherit
As BRIEF_DEF11 (R522-7 with rename / port per row; ruling 9; NF532-4 identity by symeq.py, with a census of every landed emitter when a
name would make a short copy pick-any; RN564-2; R-WFB1-AMBIG; R524-1; one PDB set = proven; T3-named rows held unless your run is that
port; no made-up name where a PDB name exists). Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every**
grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: DEF11's plus
**`engine/CThingComponentSet.h` and `engine/CSmallVector.h`** (ruling 1; add-only; CSmallVector.h needs the transitive includer proof).
BEH15 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x006772D0 CThingBaseDef::CThingBaseDef** onto the shared headers (inline CThingComponentSet ctor opt-in, `signed char` Size opt-in), so
   its `??_GCParentDefClassBase` copy is retail's; then **pdcbG** (0x004303F0 thin row) with the `??1CParentDefClassBase` debt (`PRIORITY
   def13`) settled in the same unit; re-run the 657-source census with symeq.py.
2. `PRIORITY def13` respells 0x00434110 / 0x006314B0 / 0x00631510; **0x00746EB0** (PDB spelling from all three sets, else a best-guess with a
   descriptive line) with its callers 0x0062AA70 / 0x0062AB00.
3. 0x0062CBB0; 0x00404C70 with the DXUT ImeUi callees 0x00CB48A0 / 0x00CB3570 (SDK names, C++ rows); 0x0062A180.
4. 0x013B8A98 / 0x013B8AAC (`PRIORITY def7` / `def8`); the R1 follow-up (def side); the `PRIORITY def12` family line (0x01230BA0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand
back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End
with a short report.
