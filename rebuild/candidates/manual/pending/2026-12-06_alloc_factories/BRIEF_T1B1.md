# Agent T1B1 (2026-12-08): the last 71 tier-1b rows

Tier 1 is finished, and 113 of tier 1b's 184 rows have landed. You author the **71 still unlanded** (owner, 2026-12-08: "A takes tier 1b"). The
list is `$S/t1b_rows.tsv`: address, module, name, length, leaf. It is the unlanded part of `POOL_T1B.tsv`.
- 58 NScript quest / village scripts and their helpers (CQ_*, CV_*, CQR_*, CHTG_*, CHenchman*, ...), real bodies of 69 to 14,610 B;
- 6 CWorld `EA*` game-event handlers;
- 4 CAIStateGroup_OpinionReactionRoot members;
- CThingMarker::Alloc, CPermanentBarrier and a few more.

Each row has one PDB name, bound by landed callers. Your worktree's manifest already carries the 71 rows. Your worktree HEAD is the commit that
added this brief.

**Owner (2026-12-08):** account B (the other Claude account, branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows.
**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your 71 is. If a fix would need such an
address, hold the row and record it in RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B1; W=$S/w23/wt_T1B1; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- BRIEF_COMMON's old scratchpad path is a symlink to `$S`, so either works.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk is tight** (about 1 to 2 GB free machine-wide). Delete each `$A/lvw*` grade directory once its batch is recorded, and never copy the
  worktree.

## Read
1. In this folder: `BRIEF_COMMON.md` (the method per row, the grade command, hand-back), `BRIEF_BEH.md`, `BRIEF_BEH3.md` (tier 1b's first
   brief: smallest first, the relocation-symbol check, the hold list), and `README.md` ("R1 ruled").
2. The landed tier-1b precedents: `rebuild/candidates/manual/batches/2026-12-06_landing_beh*` and `2026-12-0[67]_landing_*` records whose rows
   are quest-script members (e.g. `grep -l 'CQ_' rebuild/candidates/manual/batches/2026-12-0*_landing_beh*/README.md`). Their rows are your
   form models.
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`, especially AUTH30 (script members through the shared header)
   and 2026-11-24 (a new row whose leaf calls a NEQ copy).
4. The tool kits: `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/beh66/` and `agent_kits/earlier/` (ORIGIN.tsv; relocsym2.py, clc.sh,
   mknohdr.py). Copy what you use into `$A/tools/`.

## Rules
- Everything in BRIEF_COMMON / BRIEF_BEH3.
  - Byte purity: no `__asm` / naked / `_emit`.
  - Shared headers, with add-only opt-ins in `$A/HEADERS`; hdrcheck2 must give `=same` for every existing macro.
  - Names: exact PDB spellings. A made-up callee name is never landed. If a callee row's landed spelling is wrong, put it in NAME_FIXES.tsv and
    hold the row if it needs that fix.
  - Strict headers + strict leaf grading.
- **Header set:**
  - Yours: `engine/NScript*.h`, `engine/CQ_*.h`, `engine/CV_*.h`, `engine/CScript*.h`, `engine/CAIStateGroup_OpinionReactionRoot.h`, the
    headers of the helper classes in your list, and `engine/CWorld.h`.
  - `engine/CWorld.h` and `engine/CThing*.h` have very large includer sets: add-only opt-ins only, and list every macro you add in NOTES.md.
  - **Not yours** (agent DEF59 runs at the same time): `engine/CTCIdleScheduler.h`, `engine/CTCInventory*.h`, `engine/CTCFishing.h`,
    `NUISystem_CComponent*.h`, `NUISystem_CClickable.h`. The def headers (`engine/*Def.h`, `CDefClassBase.h`, `CSubDefClassBase.h`,
    `CParentDefClassBase.h`) are not yours either: request them in HEADER_REQUESTS.tsv.
  - A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started.
- Never repeat a failing call more than twice with the same arguments.

## Order and size
Smallest first, in batches of about 12 rows named `b1`, `b2`, .... Stop after about 40 rows graded (matched or held), or when your context
runs low. Keep tool output short.

## Hand-back (per batch `$A/batches/bN/`, the coordinator's `batch_template.sh` form)
- **Oracle:** `rows.tsv` (header `address module name length`, exactly the rows you hand back as matched). Make its oracle with
  `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B_bN`, so it lands at `$S/batch/T1B_bN_oracle.tsv`. The coordinator
  uses prefix `T1B_` and run name `bN`.
- **Payload and grade:** `payload.json` (matched rows only) and `vland.log` (strict grade, read-only; never `--land`).
- **Per-row results:**
  - `VERDICTS.tsv`, every row graded, held rows with their reason;
  - `SELF_SYMBOLS.tsv` (header `address symbol status leaf_given`);
  - `TABLE_CHANGES.tsv` (header `action symbol target witness note`; usually header only for new rows);
  - `HEADERS_TOUCHED.txt` with the hdrcheck2 line per header;
  - `DERIVED_TABLE_CHANGES_proposed.tsv` if a slot witness proposes lines.
- **Tracker:** `EXPECTED_MOVES.tsv` (header `address old new`).
- **Running files in `$A/`:** NOTES.md (with the count), NAME_FIXES.tsv, RULINGS_NEEDED.tsv, HEADER_REQUESTS.tsv, DESCRIPTIVE_NAMES.tsv (it
  should be empty: every row has a PDB name), HELD.tsv, DEBT.tsv (if any).
- List every reloc_bindings line a batch deletes or respells.

End with a short report: rows matched / held per batch, header opt-ins added (with macros), rulings needed, name fixes.
