# Agent DEF11 (2026-12-06): the def lane after DEF10

You replace agent DEF10 (its sheatheG and gsr landed, `batches/2026-12-06_landing_def10_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF10.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF11`). Workspace
   `$S/w23/agentDEF11` (write only there); worktree `$S/w23/wt_DEF11` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def10_sheatheG/README.md`** (rulings 1-2) and the DEF9 / BEH10 records it cites.
3. **`$S/w23/agentDEF10/`** (NOTES.md, HELD.tsv, gen/ incl. mksbx.py and lcrest.py, **runs/pdcbG ready to extend**), read-only: copy what you
   use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, **symeq.py**).

## Rules you inherit
As BRIEF_DEF10 (R522-7 with rename / port per row; ruling 9; NF532-4 with the identity waiver proved by `symeq.py`, and when a row's name
would make a landed object's short copy pick-any, compile every landed source that names the class and list each copy; RN564-2; R-WFB1-AMBIG;
R524-1; one PDB set = proven; T3-named rows held unless your run is that port and closes it on the shared header; no made-up name where a PDB
name exists). Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set as DEF10's. BEH14 runs at the same time (it holds CThing.h,
CClass.h, CClassFactory.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **pdcbG as one unit** (ruling 2): 0x004303F0 `??_GCParentDefClassBase@@UAEPAXI@Z` with the NUISystem::CUIDef ctors 0x0062FE60 / 0x006303C0
   moved to the `FABLE_RETAIL_CPARENTDEFCLASSBASE` branch (R1 implicit dtor) if their own bytes still match; re-list all 74 emitters with symeq.py.
2. 0x0085C190 (C3DVector members, add-only); the CWorld rows 0x0062D3D0 / 0x0062BB70 / 0x0062B8E0 / 0x0062AE50.
3. 0x0062CBB0; 0x00404C70 with the DXUT ImeUi callees 0x00CB48A0 / 0x00CB3570 (SDK names, C++ rows); 0x0062A180, 0x0062AA70 / 0x0062AB00.
4. 0x013B8A98 / 0x013B8AAC (`PRIORITY def7` / `def8`); the R1 follow-up (def side); the `PRIORITY def12` family line (0x01230BA0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand
back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End
with a short report.
