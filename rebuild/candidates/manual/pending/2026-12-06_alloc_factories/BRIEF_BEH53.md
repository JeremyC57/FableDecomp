# Agent BEH53 (2026-12-07): the behaviour lane after BEH52

You replace agent BEH52 (its uRS / uNG landed, `batches/2026-12-07_landing_beh52_*`; uLU is held again, R52-1; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH52.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH53`). Workspace
   `$S/w23/agentBEH53` (write only there); worktree `$S/w23/wt_BEH53` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh52_uNG/README.md`** (rulings R52-1 / R52-2, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / DEBT.tsv; the BEH51 record `2026-12-07_landing_beh51_uCS/README.md` (R51-A to R51-D).
3. **`$S/w23/agentBEH52/`** (NOTES.md, runs/uLU incl. logs/linkt.txt, tools/), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH52. Header set: BEH52's plus engine/CCreatureAction_NymphGetHitDie.h. stlport/ and fable_algorithm.h are the def lane's. Before
editing a header not named here, check it is not in BRIEF_DEF45.md's set and say which in NOTES. land_check has no T3PORT switch: give the
exact T3 line to retire in T3_PULL.tsv (no header line); never hand back a run that passes only with a patched land_check. No run may make any
landed row's object newly NEQ (R41-1 / R51-A), **nor make any pair of landed objects newly fail a VC7.1 link** (R52-1: a stand-in body under a
PDB spelling that another landed row defines NODUPLICATES gives LNK2005; link-test every stand-in you keep against its symbol's owner). A
gained non-EQ copy at a table address is accepted only when byte-identical to a copy another landed object emits (R50-4), or by ruling. A
made-up name you keep needs a DESCRIPTIVE_NAMES line. Never use pkill. Never write a landed address in `0x` form in a proposed T3 line. A
relabel.tsv has no header line. Never propose a table line binding a made-up spelling, giving an address a second spelling, or making a symbol
multi-target. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back. Evidence files hold address
+ mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF45 runs
at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The thing_manager.obj chain, so uLU needs no stand-in:** port 0x005239C0 (`RuntimeSaveEntities`; about ten row-local models) and
   0x005252B0 (`SaveThingsOnLevelReadyForUnloading`, BEH51's PrepareForLimbo lead = CThing slot 42 `OnNonKillingLevelUnload`) onto the shared
   headers; the real 0x00521EB0 / 0x00522160 bodies already sit on the shared headers in the Option S owner 0x00523CF0. Then re-gate BEH52's
   held uLU (0x00525CD0 / 0x00525D90 / 0x005271B0 thunk-helper form / 0x005252B0 / 0x004FEEC0) with the real callee visible or declared, so it
   keeps no stand-in, and link-test the pair. nf310's 0x00525CD0 line goes in uLU's T3_PULL.
2. **BEH50's eight vftable leads** (0x006F8180, 0x006F8980, 0x006F8390, 0x008EDB90, 0x008EDBD0, 0x008ED650, 0x0073D860, 0x00861E00), each on its
   class's full slot model so vtgate2 passes.
3. The 0x00859A20 public-FinishAction callers (about 28 rows; the uFA recipe), found by relocation, not by source regex.
4. The older `PRIORITY beh53` lines; 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10;
   SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained pick-any copy at a table address),
vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot rows); hdrcheck2 `=same` plus the includer proof; a scan of
every respelt symbol's retail callers; a link test for every stand-in kept. No git; write only under `$A`; kill only your own PIDs. Hand back per
run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, DEBT.tsv
if any, EXPECTED_MOVES_ALL.tsv (net moves, header line) and the landing order. End with a short report.
