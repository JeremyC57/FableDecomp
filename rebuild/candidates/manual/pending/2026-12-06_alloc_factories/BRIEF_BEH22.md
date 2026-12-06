# Agent BEH22 (2026-12-06): the behaviour lane after BEH21

You replace agent BEH21 (its rsG / rsV landed, `batches/2026-12-06_landing_beh21_*`; held_rsVd held; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH21.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH22`). Workspace
   `$S/w23/agentBEH22` (write only there); worktree `$S/w23/wt_BEH22` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh21_rsG/README.md`** (ruling 1) and its AGENT_NOTES.md; the R-LINKORDER-1
   record format in `rebuild/candidates/manual/pending/2026-12-03_park50_continuation/PRED/assassins/README.md` ("all four conditions").
3. **`$S/w23/agentBEH21/`** (NOTES.md, **runs/held_rsVd**, tools/), `agentBEH20/runs/rsPC`, `agentBEH19/runs/rsC`, read-only: copy what you
   use. Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH21. Land each run from its own `runs/<run>/HEADERS`. Measure EXPECTED_MOVES after your relabel.tsv and with only the derived
lines slotscreen would keep. A respelt row's test prints its registered PassPattern. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: BEH21's (the CThing family incl. CThingSwitch.h, CThingPhysicalSwitch.h,
CThingHolySite.h, CThingNoise.h) and stlport/fable_containers.h's `_BITSET_CTOR` block (hand back as a unified diff), minus the def lane's.
Before editing a header not named here, check it is not in BRIEF_DEF18.md's set and say which in NOTES. DEF18 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **held_rsVd** (~CThingVillage 0x0083B390 + thin `??_GCThingVillage` 0x00529A40): write the four-condition R-LINKORDER-1 record with
   retail evidence (disassembly of 0x00529A40 and the retail vftable slot 0) and a DEBT.tsv line; hand back the run with it.
2. **0x00838BA0 CThingGameObject::WorldUpdate group** (self + three made-up `GetState` binders; T3 nf315 / nf386; prove the three `== 1`
   binders first); fixes 0x006A6880's binder spelling.
3. **The 0x004C9030 unit:** CThingNoise vftable overrides + 0x008385B0 / 0x00838530 + rsC + rsPC (re-measure its 0x004C73B0 line) + nf310's
   ~CThing NoThings spelling (agentBEH19/runs/rsCx/held_dtor), with T3 nf437's seven rows listed and those that close named. Split only where
   no address is left with two spellings.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
