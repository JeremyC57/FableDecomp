# Agent DEF13 (2026-12-06): the def lane after DEF12

You replace agent DEF12 (its tbd and pdcbG landed, `batches/2026-12-06_landing_def12_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF12.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF13`). Workspace
   `$S/w23/agentDEF13` (write only there); worktree `$S/w23/wt_DEF13` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def12_pdcbG/README.md`** (rulings 1-4) and the DEF11 record it cites.
3. **`$S/w23/agentDEF12/`** (NOTES.md, HELD.tsv, gen/ incl. ppinc_all.sh, trk.py and the 657-source census, runs/blur and runs/orm ready to
   extend), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py).

## Rules you inherit
As BRIEF_DEF12 (R522-7 with rename / port per row; ruling 9; NF532-4 identity by symeq.py, with a census of every landed emitter when a
name would make a short copy pick-any; RN564-2; R-WFB1-AMBIG; R524-1; one PDB set = proven; T3-named rows held unless your run is that
port; no made-up name where a PDB name exists). RESULTS.tsv old / new columns hold bare symbols only. Runs in land_scripted format with
EXPECTED_MOVES.tsv; land_check pre run by you (the coordinator adds your claim line; a claim-only FAIL is fine). **Every** grade, compile
and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: DEF12's plus
**`engine/CReactionFrequencyTraitsArray.h`** (add-only; for 0x00679560). BEH16 runs at the same time (it holds CThing.h, CClass.h,
CClassFactory.h, CThingObject.h, CThingManager.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def14`:** the `??_G` respells 0x00430480 CControlsDef and 0x00677360 CThingBaseDef (0x006772D0 is a ready witness); the R1
   form check for 0x00430430 / 0x00431DF0 (ruling 4); **blur** 0x0067C4D0 as an owner-TU port with 0x0067C520 (ruling 1) and **orm**
   0x00679560 (header granted; census its `_M_erase` copies), which settles the rest of the `??1CParentDefClassBase` debt.
2. `PRIORITY def13` respells 0x00434110 / 0x006314B0 / 0x00631510; 0x00746EB0 (PDB spelling from all three sets, else a best-guess with a
   descriptive line) with its callers 0x0062AA70 / 0x0062AB00.
3. 0x0062CBB0; 0x00404C70 with the DXUT ImeUi callees 0x00CB48A0 / 0x00CB3570 (SDK names, C++ rows); 0x0062A180.
4. 0x013B8A98 / 0x013B8AAC (`PRIORITY def7` / `def8`); the R1 follow-up (def side).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand
back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End
with a short report.
