# Agent BEH21 (2026-12-06): the behaviour lane after BEH20

You replace agent BEH20 (its rsPA / rsPA2 / rsPB landed, `batches/2026-12-06_landing_beh20_*`; rsPC held; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH20.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH21`). Workspace
   `$S/w23/agentBEH21` (write only there); worktree `$S/w23/wt_BEH21` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh20_rsPA/README.md`** (ruling 1, next steps) and its AGENT_NOTES.md (the
   0x005299C0 probe triage).
3. **`$S/w23/agentBEH20/`** (NOTES.md, **runs/rsPC** staged, HEADERS/engine/CThing.h with `_OPERATORDELETE`, tools/) and
   **`$S/w23/agentBEH19/runs/rsC`**, read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py,
   vtgate2.py).

## Rules you inherit
As BRIEF_BEH20. A respelt row's new behaviour test prints the row's registered `PassPattern` (build_candidates.ps1; old rows use
`PASS_<addr>`). Measure EXPECTED_MOVES after applying your relabel.tsv. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: BEH20's plus CThingGameObject.h's and CThingVillage.h's override
opt-ins (already in the CThing family) and CThingSwitch.h. Before editing a header not named here, check it is not in BRIEF_DEF17.md's set
and say which in NOTES. DEF17 runs at the same time (it holds a `_List_base` opt-in in stlport/fable_containers.h: hand back any change to
that file as a unified diff).

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY beh21`, the 0x005299C0 unit** (T3 nf374's port): CThingGameObject.h / CThingVillage.h override opt-ins; self respells
   0x005298E0 SetThingStandingOn, 0x00838A40 (5 binders), 0x00838BA0 (4 binders), 0x0083B610, 0x00529A20; thin `??_G` 0x005298C0; the +0x24
   PThingStandingOn construction DIFF. Sub-units are fine when each leaves no address with two spellings.
2. **CThingNoise** for 0x008385B0 / 0x00838530 (T3 nf437: list all seven of its rows and which close).
3. **rsC + rsPC together** once every binder of 0x004C9030 binds `??0CThing@@IAE@K@Z`; NoThings 0x013B8A20 with them.
4. The CThingPhysical slot-owner respells in `PRIORITY beh21` (0x006A4CF0, 0x006A5AF0, 0x006A4D20, 0x006A6880, 0x004C73B0) as they fit.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
