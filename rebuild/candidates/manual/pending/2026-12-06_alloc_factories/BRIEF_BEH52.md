# Agent BEH52 (2026-12-07): the behaviour lane after BEH51

You replace agent BEH51 (its uCS landed, `batches/2026-12-07_landing_beh51_uCS`; uLU is held for R51-A; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH51.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH52`). Workspace
   `$S/w23/agentBEH52` (write only there); worktree `$S/w23/wt_BEH52` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh51_uCS/README.md`** (rulings R51-A to R51-D, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / RULINGS_NEEDED.tsv.
3. **`$S/w23/agentBEH51/`** (NOTES.md, runs/uLU, the held run, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH51. Header set: BEH51's plus the 62 sequence headers uCS changed and engine/CThingManager.h. stlport/ and fable_algorithm.h are the
def lane's. Before editing a header not named here, check it is not in BRIEF_DEF44.md's set and say which in NOTES. land_check has no T3PORT
switch: give the exact T3 line to retire in T3_PULL.tsv (no header line); never hand back a run that passes only with a patched land_check.
No run may make any landed row's object newly NEQ, including a row of the same run (R41-1, landing beh51 ruling R51-A). A gained non-EQ copy at
a table address is accepted only when byte-identical to a copy another landed object already emits (R50-4), or as an explicit ruling. A made-up
name you keep needs a DESCRIPTIVE_NAMES line. Never use pkill. Never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv
has no header line. Never propose a table line binding a made-up spelling, giving an address a second spelling, or making a symbol
multi-target. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back. Evidence files hold
address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
DEF44 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **uLU, re-gated (R51-A):** test whether the vcall-thunk row 0x005271B0 (`??_9@$BKM@AE`) needs 0x00525CD0's source. Emit the thunk from a
   TU that only takes `&CThing::OnLevelUnload` under the same headers and macros (the R48-3 helper form) and compare its leaf and pk. If it
   matches, hand back uLU with that thunk row, so no object becomes newly NEQ; 0x00525CD0 / 0x00525D90 then carry the SaveThings stand-in as
   an R42-2 case (an already-NEQ copy changed; DEBT.tsv line per object; say whether pk shows it pickany or strong against 0x005252B0's own
   landed self, F39-1). If it does not, read why 0x0043E420 needed the include and say so. Then the stand-in chain itself if context allows:
   0x005252B0, 0x005239C0 (`RuntimeSaveEntities`), 0x00521EB0 / 0x00522160, so the stand-in can go. R51-B / C / D are accepted (README).
2. **BEH50's NAME_FIXES leads:** 0x006F8180, 0x006F8980, 0x006F8390, 0x008C9F40, 0x008EDB90, 0x008EDBD0, 0x008ED650, 0x0073D860, 0x00861E00;
   BEH51's lead (0x005252B0's row-local `PrepareForLimbo` is CThing slot 42 `OnNonKillingLevelUnload`).
3. The 0x00859A20 public-FinishAction callers (about 30 rows, one port family).
4. The older `PRIORITY beh52` lines; 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10;
   SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained pick-any copy at a table address),
vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot rows); hdrcheck2 `=same` plus the includer proof; a scan of
every respelt symbol's retail callers. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md,
RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, EXPECTED_MOVES_ALL.tsv (net moves,
header line) and the landing order. End with a short report.
