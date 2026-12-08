# Agent T1B2 (2026-12-08): the last 36 tier-1b rows

You replace agent T1B1, whose 35 rows landed (`batches/2026-12-08_landing_t1b1_b1..b3`; read its README and rulings RT1B-1 and 2-4). The 36
still unlanded rows are `T1B2_ROWS.tsv` in this folder (address, module, name, length, leaf; also `$S/t1b2_rows.tsv`):
- 3 rows T1B1 held: 0x00D720E0 (waits for the 0x00D72160 ctor respell, `PRIORITY beh70`: hold it again unless you can prove and hand back
  that respell as a NAME_FIXES line with a port), 0x0052AD00 CThingMarker::Alloc (needs the full CThing virtual model), 0x00E200B0 (the
  inline ~CScriptThing split; T1B1's three attempts are in `landing_t1b1_b1/held/`);
- 0x00EA85E0 UnLimboSword, 4 CAIStateGroup_OpinionReactionRoot members, 6 CWorld `EA*` handlers, and the larger quest / village script
  members (up to 14,610 B).

Each row has one PDB name. Your worktree's manifest already carries the 36 rows (an uncommitted local addition). Your worktree HEAD is the
commit that added this brief.

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your 36 is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B2; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- T1B1's workspace `$S/w23/agentT1B1/` (NOTES.md with build recipes, tools/, stubinc/, HEADERS/) stays on disk. Read it only.
- **Disk is tight** (a few GB free machine-wide). Delete each `$A/lvw*` grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH3.md`, `BRIEF_T1B1.md` (method, grade command, hand-back) and `README.md`.
2. `rebuild/candidates/manual/batches/2026-12-08_landing_t1b1_b1/README.md` and its AGENT_NOTES.md: the form models for script members
   (out of class, through a shared-header declaration opt-in; RT1B-1) and nested Allocs (in-class form).
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`, especially AUTH30 and 2026-11-24.

## Rules
- Everything in BRIEF_T1B1's "Rules": byte purity, shared headers with add-only opt-ins (hdrcheck2 `=same` for every existing macro),
  exact PDB names, strict headers + strict leaf, inferred statements listed in DEBT.tsv.
- **Header set:**
  - Yours: `engine/NScript*.h`, `engine/CQ_*.h`, `engine/CQR_*.h`, `engine/CV_*.h`, `engine/CScript*.h`, `engine/CHeroBoastsScript.h`,
    `engine/CExpression_FollowScript.h`, `engine/CAIStateGroup_OpinionReactionRoot.h`, the headers of the helper classes in your list, and
    `engine/CWorld.h` / `engine/CThing*.h` (add-only opt-ins only; list every macro you add in NOTES.md).
  - **Not yours:** `engine/CSalSw*.h` (agent NFB1 runs at the same time), the DEF lane's headers (`engine/CTCIdleScheduler.h`,
    `engine/CTCInventory*.h`, `engine/CTCFishing.h`, `NUISystem_*.h`, the def headers), `engine/NCreatureMode*.h`,
    `engine/CLevelScriptNoMasterBase.h`, and B's recent headers (`engine/CCombatAction_*.h`, `engine/CCreatureAction_*.h`,
    `fable_user_profile.h`). Request changes in HEADER_REQUESTS.tsv.
  - A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Order and size
Smallest first, in batches of about 8 to 12 rows named `b1`, `b2`, .... The larger rows take longer: stop after about 25 rows graded
(matched or held), or when your context runs low. Keep tool output short.

## Hand-back
As BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B2_bN`, prefix
`T1B2_`, run name `bN`), with the running files in `$A/`. End with a short report: rows matched / held per batch, header opt-ins added (with
macros), rulings needed, name fixes, reloc_bindings lines added / deleted / respelt.
