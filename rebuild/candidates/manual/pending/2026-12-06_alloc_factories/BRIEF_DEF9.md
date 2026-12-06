# Agent DEF9 (2026-12-06): the def lane after DEF8

You replace agent DEF8 (its five runs landed, `batches/2026-12-06_landing_def8_*`; your worktree HEAD is that commit). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF8.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF9`). Workspace
   `$S/w23/agentDEF9` (write only there); worktree `$S/w23/wt_DEF9` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def8_zt/README.md`** (rulings 1-3) and `2026-12-06_landing_beh10_rsA/README.md`
   (ruling 0: R522-7).
3. **`$S/w23/agentDEF8/`** (NOTES.md, HELD.tsv, gen/ incl. trk.py and lcrest.py, runs/ as the run format), read-only: copy what you use.

## Rules you inherit
As BRIEF_DEF8, plus: **R522-7** — a respell inside a row-local model changes name / access / qualifiers only; a new vptr, member, local class
where `engine/<Class>.h` exists, or layout change is a port onto the shared header (add-only opt-in, hdrcheck2 `=same`, includers preprocess
identically). State rename or port for every row (DEF8's R522_7.tsv is the format). A T3-named row is held unless your run is that T3 port and
closes it on the shared header (ruling 1 grants the 0x005CC091 unit's T3 lines to the def lane). Never introduce a made-up name where a PDB
name exists; anonymous-namespace PDB spellings take a `basis pdb` descriptive line (tracker convention). Before handing back, leave scratch
(objects, grade dirs) out of `runs/` and keep the workspace small: the session disk filled once today. The six BEH-set headers stay granted
to the def lane; BEH11 runs at the same time (and holds CClassFactory.h / CThing.h).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The CWorld rows the DEF8 units unblocked**: 0x0062B5B0 (after useobj), 0x0062D190 (after hrdummy; class from the owner row), 0x0062CA20
   (after sheathe1); then 0x0062D3D0, 0x0062BB70, 0x0062B8E0 and 0x0062AE50 (a third form for its register allocation).
2. **`PRIORITY def11`**: the six CCombatActionBase virtuals (0x00856190, 0x008562D0, 0x008562E0, 0x008562F0, 0x00856300, 0x00857D10; verify
   full signatures), 0x006A08F0 (verify the ICF owner), 0x006924B0, 0x00668610, and the 0x006DD980 SheatheTrophy port (removes a made-up `v00`).
3. **The T3 ports granted by ruling 1-2**: the 0x005CC091 unit (binders 0x006DF970 / 0x008CD820 + table `replace`), then 0x004303F0 with
   0x009FC550's one name; 0x0085C190 (C3DVector members, add-only).
4. 0x0062CBB0; 0x00404C70 with the DXUT ImeUi callees (SDK names, C++ rows); 0x0062A180, 0x0062AA70 / 0x0062AB00; then 0x013B8A98 /
   0x013B8AAC and the R1 follow-up (def side).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, the every-`??_7` vftable gate; hdrcheck2
`=same`. Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md,
RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
