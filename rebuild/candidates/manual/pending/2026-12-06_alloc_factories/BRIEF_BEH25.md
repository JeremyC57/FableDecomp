# Agent BEH25 (2026-12-06): the behaviour lane after BEH24

You replace agent BEH24 (its u4C9030 landed, `batches/2026-12-06_landing_beh24_u4C9030`: the 0x004C9030 unit is done; your worktree HEAD is
the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH24.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH25`). Workspace
   `$S/w23/agentBEH25` (write only there); worktree `$S/w23/wt_BEH25` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh24_u4C9030/README.md`** (rulings 1-2, the open list) and its AGENT_README.md /
   AGENT_NOTES.md (recipes: trksim2, VTG_EXTRA, the post-landing shadow pk).
3. **`$S/w23/agentBEH24/`** (NOTES.md, tools, runs/u4C9030/src for the landed text), read-only: copy what you use. The new-row recipe is in
   `..._def14_*` / `..._def11_*` records (manifest row, `chunk_pool/oracle_from_exe.py`, strict vland, objcheck9). Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH24. Header set: BEH24's (the CThing family incl. CThingNoise.h, CThingMarker.h, CTCNoise.h, CThingSoundEmitter.h). Before
editing a header not named here, check it is not in BRIEF_DEF20.md's set (the NUISystem headers are DEF20's) and say which in NOTES. Measure
EXPECTED_MOVES after your relabel.tsv and with the derived lines that would really apply (check each derived target's manifest name; skip
`??_E`). Retail disassembly in evidence files is address + mnemonic only, no byte column. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF20 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x00838580 `?ConstructFromParams@CThingNoise@@AAE_NJABVC3DVector@@@Z`** as a new thin row of 0x008385B0 (ruling 2): hand back the
   manifest row line with the run.
2. **The three landed callers 0x00529B00, 0x007031C0, 0x00837C70** that call 0x005296B0 as `??0CThing@@QAE@J@Z`: port each onto the shared
   headers so it binds `??0CThingPhysical@@...` (the landed spelling of 0x005296B0).
3. **T3 nf437's six rows** 0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30 onto CThing.h GetTC (as 0x008385B0 did),
   closing the family line when the last one lands.
4. If context remains: the behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
