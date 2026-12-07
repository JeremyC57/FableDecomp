# Agent BEH48 (2026-12-07): the behaviour lane after BEH47

You replace agent BEH47 (its uON1-4 / uGD / uLC2 landed, `batches/2026-12-07_landing_beh47_*`; nf303 closed; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH47.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH48`). Workspace
   `$S/w23/agentBEH48` (write only there); worktree `$S/w23/wt_BEH48` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh47_uON1/README.md`** (rulings 1-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH46 record `2026-12-07_landing_beh46_uOC/README.md` (HELD.tsv lists the 60 `??_G` rows); the BEH37
   record (`held_uSK/`).
3. **`$S/w23/agentBEH47/`** (NOTES.md, tools/) and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use. Shared coordinator
   tools: `$S/w23/tools/` (incl. vtmi.py).

## Rules you inherit
As BRIEF_BEH47. Header set: BEH47's plus every action / sequence header BEH47 changed or created (ForcePushInto, TrollIdle, MidAttack360 are
hand-written on ruling 2's form: no members beyond the PDB base, sizeof pinned from retail). stlport/fable_containers.h is the def lane's.
Before editing a header not named here, check it is not in BRIEF_DEF39.md's set and say which in NOTES. A made-up name you keep needs a
DESCRIPTIVE_NAMES line. Never use pkill. Never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line.
Never propose a table line binding a made-up spelling, nor an `add` giving an address a second spelling. Derived `??_E` slot lines are never
applied. Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile,
hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF39 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The eleven pointer-form action ctors** (0x008B8200, 0x00906B40, 0x00908000, 0x00908160, 0x00908340 with caller 0x00907D00, 0x00908270,
   0x0090A700, 0x0090A690, 0x008BC8C0, 0x008BB450, 0x008BB500) to their PDB reference forms, ending the split_fixable states uON4 left; the
   made-up GenericResponseToDrain binder at 0x008BFD60.
2. **The 60 CCombatSequence `??_G` rows** with made-up `?ScalarDeletingDestructor@<C>@@` selves, on uGD's pattern, in runs of related rows.
   nf293's FAMILY UNIT line (re-keyed to 0x008B8200) closes when 1 and 2 are done.
3. The six InterruptableNearAttack local declarers; the `??_G` leads 0x0097D130 / 0x008C0020 / 0x008C0040; 0x008BB6F0; 0x00525CD0
   CThingManager::OnLevelsUnload (retires the R37-4 debt in 0x00525D90).
4. 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10; the public FinishAction callers;
   SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
EXPECTED_MOVES_ALL.tsv (net moves) and the landing order. End with a short report.
