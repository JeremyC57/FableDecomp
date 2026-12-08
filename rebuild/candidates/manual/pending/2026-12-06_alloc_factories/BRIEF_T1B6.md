# Agent T1B6 (2026-12-08): tier 1b after T1B5 (0x0062A180 with the CCreatureAction_* unit, then the larger script rows)

You replace agent T1B5. Its two rows landed (`batches/2026-12-08_landing_t1b5_{b1,b2}`); its held row and requests are at
`pending/2026-12-08_t1b5_held/` (README with ruling R-T1B5-1, AGENT_NOTES.md with its recipes, AGENT_HEADER_REQUESTS.tsv, AGENT_NAME_FIXES.tsv).
The 26 still unlanded rows are `T1B6_ROWS.tsv` in this folder. Queue line: `PRIORITY t1b6` in `naming/NAME_FIXES_QUEUE.tsv`.

**Do these first, in order:**
1. **`p62a180` (a land_scripted port run, then the row):** R-T1B5-1 grants you the six headers engine/CCreatureAction_{PlayerInteractionGreet,
   PlayerInteractionInsult,PlayerInteractionThreaten,PlayerInteractionBribe,PlayerInteractionFlirt,TavernGameMasterInteraction}.h for add-only
   declaration opt-ins: the user ctor `(CThingCreatureBase&, CThing*)` always (Ego_r + FableWin ??0...@@QAE@AAVCThingCreatureBase@@PAVCThing@@@Z;
   ctors 0x0062DAD0 / 0x0062DBC0 / 0x0062DCA0 / 0x0062DD80 / 0x0062DE60 / 0x0062DF40), the virtual dtor only if the type records show it
   user-declared. Respell the five landed `?DestroyMembers@CCreatureAction_00628fX0@@QAEXXZ` selves (0x00628F30 / F50 / F70 / F90 / FB0) to their
   FableWin dtors `??1CCreatureAction_<Name>@@UAE@XZ` (one PDB, noted; mapping in AGENT_NAME_FIXES.tsv), porting each row and every landed binder
   so one address keeps one name. 0x00628F10 (the Greet dtor) has no landed row: bind it only. Hand that back as run `p62a180`.
2. **0x0062A180** CWorld::EAControlledCreaturePlayerInteraction as a new row on top of run 1 (batch `b1`), if it matches.
3. **The larger rows**, smallest first. Leave 0x0062CBB0, 0x0062D190, 0x00EEA240, 0x00E200B0, 0x00985A60, 0x00986830, 0x0052AD00 held
   (records in `pending/2026-12-08_t1b3_held`). T1B5 surveyed 0x00EBF390 (AGENT_NOTES.md: CScriptThing MsgIsHitBy* forwarders, CTimer).

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your rows is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B6; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- `$W` (at the commit that added this brief) is yours alone but read-only: never write, build or run any git command inside it; run Python
  with `-B`; every work directory under `$A`. Its manifest carries the unlanded tier-1b rows as an uncommitted local addition: leave it.
- T1B1..T1B5's workspaces (`$S/w23/agentT1B1/` .. `$S/w23/agentT1B5/`: NOTES.md, tools/, t2/, HEADERS/) stay on disk. Read them only.
- **Disk is tight** (about 3 GB free machine-wide). Delete each grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_T1B1.md`, `BRIEF_T1B5.md` (method, grade command, hand-back), `BRIEF_DEF59.md` (the
   land_scripted port form for run 1) and `README.md`.
2. `pending/2026-12-08_t1b5_held/` (all of it) and the T1B5 landing records.
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` (AUTH30, 2026-11-21, 2026-11-24) and the newest lines of
   `docs/pipeline/GOTCHAS.md` (landing nfb7: RESULTS.tsv `new` is each row's own full self symbol, never `unchanged`; a new test prints the
   catalog PassPattern of its row).

## Rules
- Everything in BRIEF_T1B1's "Rules": byte purity, shared headers with add-only opt-ins (hdrcheck2 `=same` for every existing macro; ppid
  proof per header), exact PDB names (one PDB set used as proven, noted), strict headers + strict leaf, inferred statements in DEBT.tsv.
- **Header set:** as BRIEF_T1B5 (NScript / CQ_* / CQR_* / CV_* / CScript* / CHeroBoastsScript / CExpression_FollowScript /
  CAIStateGroup_OpinionReactionRoot / CWorld / CThing*, add-only) plus the six CCreatureAction_* headers above. Not yours: the other
  `engine/CCreatureAction_*.h` and `engine/CCombatAction_*.h` (account B's recent work), libpk/*, CCountedPointer. Request those in
  HEADER_REQUESTS.tsv. A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Hand-back
Run 1 in land_scripted form under `$A/runs/p62a180/` (as BRIEF_DEF59). New rows as BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle
`python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B6_bN`, prefix `T1B6_`, run name `bN`), with the running files in `$A/`
(NOTES.md with the count, RULINGS_NEEDED, NAME_FIXES, HEADER_REQUESTS, DESCRIPTIVE_NAMES, HELD, DEBT, FLAGS). Stop after about 20 rows graded
or when your context runs low. End with a short report: per run / batch, rows matched / held, header opt-ins (with macros), rulings needed,
name fixes, reloc_bindings lines added / deleted / respelt.
