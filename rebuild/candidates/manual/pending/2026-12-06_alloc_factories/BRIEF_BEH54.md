# Agent BEH54 (2026-12-07): the behaviour lane after BEH53

You replace agent BEH53 (its uTM landed, `batches/2026-12-07_landing_beh53_uTM`: the thing_manager.obj chain as one Option S unit, which
supersedes BEH51/52's held uLU; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH53.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH54`). Workspace
   `$S/w23/agentBEH54` (write only there); worktree `$S/w23/wt_BEH54` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh53_uTM/README.md`** (rulings R53-1 to R53-3, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / R522_7.tsv / DEBT.tsv.
3. **`$S/w23/agentBEH53/`** (NOTES.md: the push_back expansion recipe), `$S/w23/agentBEH52/` (HELD analysis), read-only. Shared coordinator
   tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH53 (R41-1, R51-A, R52-1 included). Header set: BEH53's plus engine/CThing.h, CClassFactory.h, CQuestManager.h,
NThingManager_CEntityRuntimePersistence.h. stlport/ and fable_algorithm.h are the def lane's. Before editing a header not named here, check it
is not in BRIEF_DEF46.md's set and say which in NOTES. land_check has no T3PORT switch: give the exact T3 line to retire in T3_PULL.tsv (no
header line); never hand back a run that passes only with a patched land_check. A made-up name you keep needs a DESCRIPTIVE_NAMES line. Never
use pkill. Never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line. Never propose a table line
binding a made-up spelling, giving an address a second spelling, or making a symbol multi-target. Derived `??_E` slot lines are never applied.
Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck,
pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF46 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **BEH53's leads** (and the `??_7CCompressorZlib` model with its 7 skipped slot lines, landing beh53 ruling 5 / DERIVED_skipped_bad_vftable.tsv): the made-up non-virtual `??1CMemoryDataOutputStream@@QAE@XZ` still emitted by 0x006F92A0 / 0x004FBDE0 / 0x009B08C0 (port
   them onto the real dtor and delete the line); the five rows in BEH53's R522_7.tsv that model CQuestManager / CEntityRuntimePersistence
   locally (re-port onto the headers); the manifest row 0x005239CD that sits inside RuntimeSaveEntities' body (report what it is; do not
   delete manifest rows).
2. **BEH50's eight vftable leads** (0x006F8180, 0x006F8980, 0x006F8390, 0x008EDB90, 0x008EDBD0, 0x008ED650, 0x0073D860, 0x00861E00), each on
   its class's full slot model so vtgate2 passes.
3. The 0x00859A20 public-FinishAction callers (about 28 rows; the uFA recipe), found by relocation.
4. The older `PRIORITY beh54` lines; 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10;
   SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained pick-any copy at a table address),
vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot rows); hdrcheck2 `=same` plus the includer proof; a scan of
every respelt symbol's retail callers; a link test for every stand-in kept. No git; write only under `$A`; kill only your own PIDs. Hand back
per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
DEBT.tsv if any, EXPECTED_MOVES_ALL.tsv (net moves, header line) and the landing order. End with a short report.
