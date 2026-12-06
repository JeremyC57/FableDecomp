# Agent BEH20 (2026-12-06): the behaviour lane after BEH19

You replace agent BEH19 (its rsDC landed, `batches/2026-12-06_landing_beh19_rsDC`; rsC held; your worktree HEAD is the later DEF/BEH landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH19.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH20`). Workspace
   `$S/w23/agentBEH20` (write only there); worktree `$S/w23/wt_BEH20` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh19_rsDC/README.md`** (rulings 1-3, the cascade order) and its AGENT_NOTES.md.
3. **`$S/w23/agentBEH19/`** (NOTES.md, **runs/rsC** and **runs/rsCx/held_dtor** staged and graded, tools/), read-only: copy what you use.
   Shared coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH19 (R522-7; ruling 9 with vtgate2 on every emitted `??_7`; NF532-4 identity by symeq.py; RN564-2; R-WFB1-AMBIG; R524-1; one
PDB set = proven; T3-named rows held unless your run is that port, and say so in NOTES; base-header proof by transitive includers or a diff
wholly inside unused new `#ifdef`s; moved lines pin line-based asserts; each row's `// Leaf:` is its full self). RESULTS.tsv old / new
columns hold bare symbols only. Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you (claim-only FAIL is fine).
**Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: BEH19's plus
CThingPhysical.h, CThingNoise.h, CThingVillage.h and stlport/fable_containers.h (the `_BITSET_CTOR` opt-in only, granted), minus the def
lane's. Before editing a header not named here, check it is not in BRIEF_DEF16.md's set and say which in NOTES. DEF16 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY beh20`, the CThingPhysical cascade** as one unit or as sub-units that each leave no address with two spellings: CThingPhysical.h
   override opt-in (the eleven undeclared slot overrides + the dtor so `??_GCThingPhysical` is retail's), typed HealthOverTimeEffects, the self
   respells 0x005297A0 IsFragile / 0x005297F0 PeekPMaterial / 0x006A68F0 ModifyHealth, then binder 0x005296B0.
2. **CThingGameObject** (incl. 0x005298E0 SetThingStandingOn) and **CThingVillage** vftables for 0x005299C0 (T3 nf374's port); **CThingNoise**
   for 0x008385B0 (T3 nf437 needs all seven of its rows: list them); 0x00838530's made-up alias.
3. **rsC** with BEH19's staged run once every binder of 0x004C9030 binds `??0CThing@@IAE@K@Z`; NoThings 0x013B8A20 with it.
4. If context remains: the unlanded behaviour pool rows in `$S/w23/beh_unlanded.tsv` (mostly nested NScript entity-script Allocs: in-class
   form per FableWin's inline flag), smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
