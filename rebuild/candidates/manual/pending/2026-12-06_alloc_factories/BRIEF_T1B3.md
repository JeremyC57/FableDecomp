# Agent T1B3 (2026-12-08): the last 30 tier-1b rows

You replace agent T1B2, whose 6 matched rows landed (`batches/2026-12-08_landing_t1b2_b1`, `_b1r`; read the b1 README, rulings HR-T1B2-1 and
2-3, and its AGENT_NOTES.md / AGENT_HELD.tsv; its three 0x00985A60 attempts are in `held/`). The 30 still unlanded rows are `T1B3_ROWS.tsv` in
this folder (address, module, name, length, leaf; also `$S/t1b3_rows.tsv`):
- T1B2's held rows: 0x0052AD00 (full CThing virtual model), 0x00D720E0 (waits for the 0x00D72160 ctor respell, `PRIORITY beh70`), 0x0062D190
  (calls the anonymous-namespace ctor 0x0062E9B0 of the CWorld TU: read GOTCHAS on `?A0x` (the lines from 2026-11-24 and nf252) and look for a
  landed precedent of a row calling another TU's anonymous-namespace symbol before holding it again), 0x0062B8E0 (callee 0x004379A0 lands
  as a made-up `?Run@T@@QAEXXZ`; retail is `?OnEventUnsheatheWeapon@CPlayerGui@@QAEXXZ`, Ego_r + FableWin: you may hand back that respell as
  a port of 0x004379A0's landed row in land_scripted form, then grade 0x0062B8E0 on it; retail carries a /GS cookie, so compile it with /GS),
  0x00985A60 (MarriageCommentUpdate: same length, register / frame residue), 0x00E200B0 (T1B1's inline ~CScriptThing split);
- not attempted: 0x00986830, 0x0062CBB0, 0x0062A180, 0x00EEA240, 0x00D32630 and every row of 1.8 kB or more (up to 14,610 B).

Each row has one PDB name. Your worktree's manifest already carries the 30 rows (an uncommitted local addition). Your worktree HEAD is
5cc83c9a5f (this brief is in the main checkout only; read it there).

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your 30 is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B3; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Shared worktree:** `$W` is also agent NFB3's FABLE_ROOT. It is strictly read-only for both of you: never write, build or `git` inside it;
  point every work directory under `$A`.
- T1B1's and T1B2's workspaces (`$S/w23/agentT1B1/`, `$S/w23/agentT1B2/`: NOTES.md with build recipes, tools/, HEADERS/, scratch/) stay on
  disk. Read them only.
- **Disk is tight** (a few GB free machine-wide). Delete each `$A/lvw*` grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH3.md`, `BRIEF_T1B1.md`, `BRIEF_T1B2.md` (method, grade command, hand-back) and `README.md`.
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
  - **Not yours:** `engine/CSalSw*.h` and the CCoda* / CodaBuffer* headers (agent NFB2 runs at the same time), `engine/CGameDefinitionManager.h` /
    `engine/CDefinitionManager*.h` and `engine/CFactionManager.h` (agent NFB3), the DEF lane's headers (`engine/CTCIdleScheduler.h`,
    `engine/CTCInventory*.h`, `engine/CTCFishing.h`, `NUISystem_*.h`, the def headers), `engine/NCreatureMode*.h`,
    `engine/CLevelScriptNoMasterBase.h`, and B's recent headers (`engine/CCombatAction_*.h`, `engine/CCreatureAction_*.h`,
    `fable_user_profile.h`). Request changes in HEADER_REQUESTS.tsv.
  - A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

- **The 0x004379A0 port** (if you do it): `engine/CPlayerGui.h` is yours for it (add-only). Hand it back as a land_scripted run
  `$A/runs/p4379a0/` in BRIEF_DEF59's form (RESULTS, SELF_SYMBOLS, TABLE_CHANGES with every binding it respells, relabel, rows/, tests/, orig/,
  head/, EXPECTED_MOVES), separate from the batches; 0x0062B8E0 then goes in a batch that says it lands after that run.

## Order and size
Smallest first, in batches of about 8 to 12 rows named `b1`, `b2`, .... The larger rows take longer: stop after about 25 rows graded
(matched or held), or when your context runs low. Keep tool output short.

## Hand-back
As BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B3_bN`, prefix
`T1B3_`, run name `bN`), with the running files in `$A/`. End with a short report: rows matched / held per batch, header opt-ins added (with
macros), rulings needed, name fixes, reloc_bindings lines added / deleted / respelt.
