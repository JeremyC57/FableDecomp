# Agent DEF10 (2026-12-06): the def lane after DEF9

You replace agent DEF9 (its b1 / b3, cab6 and trophy landed, `batches/2026-12-06_landing_def9_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF9.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF10`). Workspace
   `$S/w23/agentDEF10` (write only there); worktree `$S/w23/wt_DEF10` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def9_b1/README.md`** (rulings 1-5) and `2026-12-06_landing_beh10_rsA/README.md`
   (ruling 0: R522-7).
3. **`$S/w23/agentDEF9/`** (NOTES.md incl. the 14 spellings tried on 0x0062D190, HELD.tsv, gen/ incl. mkb.py with list flags, stale.sh, and
   runs/sheatheG ready to reuse), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py).

## Rules you inherit
As BRIEF_DEF9 (R522-7 with rename / port per row in R522_7.tsv; ruling 9; NF532-4 with the identity waiver; RN564-2; R-WFB1-AMBIG; R524-1;
one PDB set = proven; T3-named rows held unless your run is that port and closes it on the shared header; no made-up name where a PDB name
exists). Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: the def headers, the six granted BEH-set headers, plus
`engine/CTCActionUseBase.h` and `engine/CCombatAction_GenericStrikeResponseBase.h` (DEF9 ruling 2). BEH12 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **sheatheG as one unit** (ruling 5): 0x006A08F0 `??_GCCreatureAction_SheatheItemToInventory@@UAEPAXI@Z` plus the owner TUs 0x0069FFD0 /
   0x0069EF80 instantiating the implicit dtor so their `??_G` copy is retail's 96 bytes; close its route4-identity line.
2. **0x006F5700 port** onto CCombatAction_GenericStrikeResponseBase.h (removes `?virtual_tgt@GS@@QAEDXZ`, 0x008562F0's second name), and
   **0x00857D10** with the strike-event members on CCombatActionBase.h.
3. **0x0062D190**: a fresh approach to the `al` / `dl` choice (DEF9 tried 14 spellings); bind 0x01375751 as the Ego_d name in that run.
4. 0x004303F0 (route4-identity port; 0x009FC550's one name), 0x0085C190 (C3DVector members), then the CWorld rows 0x0062D3D0 / 0x0062BB70 /
   0x0062B8E0, 0x0062AE50; 0x0062CBB0; 0x00404C70 with the DXUT ImeUi callees; 0x0062A180, 0x0062AA70 / 0x0062AB00; 0x013B8A98 / 0x013B8AAC.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand
back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End
with a short report.
