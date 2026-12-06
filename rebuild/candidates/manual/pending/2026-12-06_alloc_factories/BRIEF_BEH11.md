# Agent BEH11 (2026-12-06): the behaviour lane after BEH10 — header ports first

You replace agent BEH10 (7 of its rows landed, `batches/2026-12-06_landing_beh10_{rsA,rsB,rsG}`; your worktree HEAD is that commit). Read,
in order:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH10.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH11`). Workspace
   `$S/w23/agentBEH11` (write only there); worktree `$S/w23/wt_BEH11` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh10_rsA/README.md`** (rulings 0-7: what landed, what was held and why), and the
   correction at the end of `2026-12-06_landing_beh9_rs1/README.md`.
3. **`$S/w23/agentBEH10/`** (NOTES.md, HELD.tsv, runs/ with every held row's ready source, tools/: holds.py, trksim.sh, vtgate2.py),
   read-only: copy what you use.

## The rule this round is about: R522-7
A respell inside a row-local model may change the name, access and qualifiers only. Making a member of a pad-modelled or non-polymorphic local
class `virtual` adds a vptr; that, a new member, a new local class where `engine/<Class>.h` exists, or any layout change is a **port onto the
shared header**: an add-only opt-in in `engine/<Class>.h` (a virtual model or a declaration), proven `=same` with hdrcheck2 and by
preprocessing the header's includers, and the row then includes the header instead of its local model. Before you hand a run back, diff each
row's `orig/` against `rows/` and say for each row whether it is a rename or a port.

## Rules you inherit
R1; ruling 9 (vtgate2 on every emitted `??_7`); NF532-4 with the identity waiver; RN564-2 (machine-checked by land_check pk); R-WFB1-AMBIG;
R524-1; one PDB set = proven; rows named in T3_PORT_QUEUE.tsv are held unless your run is that T3 port (and closes it on the shared header).
Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Header set: the BEH set (minus the six granted to DEF8) **plus `engine/CClassFactory.h` and
`engine/CThing.h`** (coordinator grant, 2026-12-06). DEF8 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **rs1's three R522-7 rows** (T3 lines `beh9rs1-R522-7`): 0x0094C7B0 GameMaster::OnActivate, 0x0096F490 PodiumEmoteNeutral::InitLeaf,
   0x00938ED0 MinionSitAtHome::IsStateGroupStillValid (removes the made-up `v00`). Check first whether the header branches the landed Allocs
   0x00902E3B / 0x009021F9 use already declare these slots. One attempt for 0x00938ED0; if it fails, say so (it would be backed out with
   0x009021F9). Close each T3 line in the run.
2. **BEH10's 12 R522-7 holds** as header ports: 0x00917AD0, 0x00919000, 0x00919020, 0x00946650, 0x00946670, 0x00917110 (+ its two table
   deletes), 0x009425E0, 0x008FDB67 (nf324: closed by a header port), 0x0096C870, 0x009174D0, 0x0096CB20, 0x00902134; and 0x00970610 /
   0x0095B280 with a `GetCreature` opt-in on CAIStateGroupBase.h (ruling 6). Then the Allocs they unblock (EatAtHome 0x00902E99, the Cover
   rows, LightWorkCandle, SitOnSeat, SitOutside, HoverHornetQueen) with BEH8's intermediate-base recipe.
3. **rsT** with a `CanAllocateClassInfo` opt-in in CClassFactory.h (relabel.tsv first), then **CThing::Alloc 0x004CD4D0** in-class through a
   CThing.h opt-in (ruling 2; one attempt, else the u1 unit form), and 0x004CA1D0 CThing::Create in the same unit if the evidence holds.
4. 0x00934920 as a run (ruling 1: lands only if land_check pk passes it under RN564-2); the GoToBed `??_G` 0x008FEB97 (`PRIORITY beh10`) in
   the rsG form; then the remaining `PRIORITY beh8` lines, CThingMarker, JackOfBladesStage3.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same`. No git; write
only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv,
HEADER_REQUESTS.tsv, and the landing order. End with a short report.
