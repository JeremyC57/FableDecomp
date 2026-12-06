# Agent BEH3 (2026-12-06): tier 1b in the behaviour header set

You continue the behaviour lane after agents BEH and BEH2 (their context ran out; 340+ of their rows landed). Read, in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH2.md` (this folder; `<YOU>` = `BEH3`). Workspace `$S/w23/agentBEH3` (write only there);
   worktree `$S/w23/wt_BEH3` (FABLE_ROOT, read-only; its manifest carries the unlanded pool + tier-1 + tier-1b rows).
2. Read-only, copy what you use: `$S/w23/agentBEH2/NOTES.md` and `$S/w23/agentBEH2/tools/` (relocsym2.py, clc.sh / clc.py, mknohdr.py),
   `$S/w23/agentBEH/NOTES.md` and `$S/w23/agentBEH/tools/`.
3. The landed records `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` (coordinator rulings).

## Task
The 115 tier-1b rows in the behaviour header set: `rebuild/candidates/manual/batches/2026-12-06_landing_def4/T1B_FOR_BEH.tsv`. These are
real bodies (71 to 14,610 B, median about 200), each with one PDB name bound by landed callers. Smallest first. For each: read the retail
bytes and the callee rows, model with the shared header (add-only opt-ins in `$A/HEADERS`, hdrcheck2 `=same` for every existing macro),
clang pre-check, grade strict headers + strict leaf, relocation-symbol check (each external = a PDB spelling AND the landed target row's
`// Leaf:` / defined symbol), ppcheck. Hold: R1 inline-ctor Allocs (e.g. CThing-family Allocs whose ctor is inlined), anything needing a
respell of a landed row (list it in NAME_FIXES.tsv instead), anything outside your header set (DEF's: engine/*Def.h, CDefClassBase.h,
CSubDefClassBase.h, CParentDefClassBase.h, and DEF's round-five rows CTCInventoryTrade / CConsole / CGameCameraManager).

Batches of about 15 rows; stop after 45 rows graded or when your context runs low (keep tool output short: counts, heads). Hand back per
batch `$A/batches/bN/` (rows.tsv, payload.json, vland.log, VERDICTS.tsv, HEADERS_TOUCHED.txt) with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv; end with a short report. Never run git; never write under the repo or a worktree; kill only your own PIDs.
