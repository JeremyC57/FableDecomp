# Agent BEH23 (2026-12-06): the behaviour lane after BEH22

You replace agent BEH22 (its held_rsVd / rsW landed, `batches/2026-12-06_landing_beh22_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH22.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH23`). Workspace
   `$S/w23/agentBEH23` (write only there); worktree `$S/w23/wt_BEH23` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh22_rsW/README.md`** ("Held": the 0x004C9030 unit's open pieces) and its
   AGENT_NOTES.md.
3. **`$S/w23/agentBEH22/stage/u4C9030`** (rsC + rsPC re-measured at HEAD, rebased CThing.h `_NOTHINGS` and fable_containers.h `_BITSET_CTOR`
   diffs, the corrected TABLE_CHANGES_draft.tsv) and BEH22's NOTES.md, read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`
   (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH22. Land each run from its own `runs/<run>/HEADERS`; hand back fable_containers.h changes as a unified diff. Measure
EXPECTED_MOVES after your relabel.tsv and with only the derived lines slotscreen would keep. A respelt row's test prints its registered
PassPattern. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set:
BEH22's (the CThing family incl. CThingNoise.h, CThingMarker.h). Before editing a header not named here, check it is not in BRIEF_DEF18.md's
set and say which in NOTES. DEF18 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The 0x004C9030 unit, as one landing:** 0x00838530 CThingNoise ctor + CThingNoise.h `_OVERRIDES` (slots 8, 19, 36), thin
   `??_GCThingNoise` 0x00838740, 0x008385B0 CThingNoise::Create (GetComponents onto CThing.h), rsC 0x004C9030 + rsPC 0x005296B0 / 0x005297D0
   (re-measured), NoThings 0x013B8A20, and nf310's ~CThing binders (0x00836A50, 0x004CD3E0, 0x00838740, 0x006A5D50) with the ~CThing
   NoThings spelling (agentBEH19/runs/rsCx/held_dtor). Every binder of 0x004C9030 must bind `??0CThing@@IAE@K@Z` after it. List which T3
   lines (nf310, nf437, nf374) the unit closes. If it cannot fit, hand back the largest sub-unit that leaves no address with two spellings.
2. If context remains: the unlanded behaviour pool rows in `$S/w23/beh_unlanded.tsv` (mostly nested NScript entity-script Allocs in the
   in-class form per FableWin's inline flag), smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
