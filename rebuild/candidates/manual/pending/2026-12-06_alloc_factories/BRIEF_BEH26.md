# Agent BEH26 (2026-12-06): the behaviour lane after BEH25

You replace agent BEH25 (its uTN and n838580 landed, `batches/2026-12-06_landing_beh25_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH25.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH26`). Workspace
   `$S/w23/agentBEH26` (write only there); worktree `$S/w23/wt_BEH26` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh25_uTN/README.md`** (rulings 1-2) and its AGENT_README.md / AGENT_NOTES.md
   (pkrun.sh, trksim2.sh with NEWFILES / MANIFEST_ROW / CATADD).
3. **`$S/w23/agentBEH25/`** (NOTES.md, HELD.tsv with the Switch / Object PDB spellings, tools), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH25. Ruling 2 there: a ctor run carries every slot respell its `??_7` needs; no slot relocates to a made-up name. Header set:
BEH25's (the CThing family incl. CThingNoise.h, CThingMarker.h, CTCNoise.h, CThingSoundEmitter.h, CThingTrackNode.h) plus CThingSwitch.h and
CThingObject.h. Before editing a header not named here, check it is not in BRIEF_DEF21.md's set (the NUISystem headers are DEF21's) and say
which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with the derived lines that would really apply (check each derived target's
manifest name; skip `??_E`). Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF21 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x00529B00 CThingSwitch ctor** as a unit with its five made-up slot owners respelt (BEH25 HELD.tsv), binding 0x005296B0 as
   `??0CThingPhysical@@QAE@K@Z`.
2. **0x007031C0 CThingObject ctor** the same way (`??_G`, OnCreate QAE, `vfunc_22` / `vfunc_40` / `vfunc_64`).
3. 0x004C7A70's five made-up binders onto `?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ`; 0x00411010's template `Transfer` spelling.
4. T3 nf437's six rows (0x0089B780, 0x0089BB30, 0x0093B8B0, 0x009547D0, 0x00954B50, 0x00954E30) onto CThing.h GetTC; then the behaviour
   pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
