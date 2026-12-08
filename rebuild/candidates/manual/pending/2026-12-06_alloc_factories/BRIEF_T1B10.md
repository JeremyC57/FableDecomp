# Agent T1B10 (2026-12-08): tier 1b after T1B9 (the remaining script rows, from 0x00E83D50)

You replace agent T1B9. Its three rows landed (`batches/2026-12-08_landing_t1b9_b1` README; AGENT_NOTES.md there has its recipes and the survey of
0x00E83D50). Its two held rows are at `pending/2026-12-08_t1b9_held` (drafts + diagnosis). T1B7's record `batches/2026-12-08_landing_t1b7_b3`
has the pick-any proof kit. The 18 still unlanded rows are `T1B10_ROWS.tsv` in this folder. Queue line: `PRIORITY t1b10`.

**Do the rows in this order, from 0x00E83D50** (T1B9 surveyed it), then 0x00E8D2D0, 0x00E4E800, 0x00D109F0, 0x00E06440, 0x00D27D20. Then, with
the context left, retry T1B9's held 0x00D0FE80 (try the generated FOR form round its cut-scene blocks first) and 0x00D767F0 (frame-slot order),
and only then the 8-14 KB rows 0x00F1CCE0, 0x00CE1C90, 0x00D45DD0. Leave 0x0062CBB0, 0x0062D190, 0x00EEA240, 0x00E200B0, 0x00985A60,
0x00986830, 0x0052AD00 held (records in `pending/2026-12-08_t1b3_held`). If one row resists after a fair effort, record why in HELD.tsv and move on.

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your rows is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B10; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- `$W` (at the commit that added this brief) is yours alone but read-only: never write, build or run any git command inside it; run Python
  with `-B`; every work directory under `$A`. Its manifest carries the unlanded tier-1b rows as an uncommitted local addition: leave it.
- Agent NFB10 runs at the same time in `$S/w23/wt_T1B2` / `$S/w23/agentNFB10`: do not touch either.
- T1B1..T1B9's workspaces (`$S/w23/agentT1B1/` .. `$S/w23/agentT1B9/`) stay on disk. Read them only (T1B7's `b3p/emit/` holds the six landed
  cut-scene emitter objects its symeq proofs used; `t2/pkproof.sh` is its pick-any proof kit).
- **Disk is tight** (about 3 GB free machine-wide). Delete each grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_T1B1.md`, `BRIEF_T1B5.md`, `BRIEF_T1B7.md`, `BRIEF_T1B8.md`, `BRIEF_T1B9.md` (method, grade command, hand-back) and `README.md`.
2. The T1B5..T1B9 landing records (`batches/2026-12-08_landing_t1b{5,6,7,8,9}_*`).
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` (AUTH30, 2026-11-21, 2026-11-24, the owner's inline-budget decision
   2026-11-08) and the newest lines of `docs/pipeline/GOTCHAS.md`.

## Rules
- Everything in BRIEF_T1B1's "Rules": byte purity, shared headers with add-only opt-ins (hdrcheck2 `=same` for every existing macro; ppid
  proof per header), exact PDB names (one PDB set used as proven, noted), strict headers + strict leaf, inferred statements in DEBT.tsv.
- **Try first (T1B8, GOTCHAS):** the generated-script FOR form `if (false) {} else for (...)` can fix a per-site inline split with no pragma.
- **Inline devices (R-T1B7-1):** scoped `#pragma inline_depth` regions are allowed under the owner's inline-budget decision only after plain
  C++ shapes fail (log them), each region scoped to the affected code, with the row's `// Inline-budget:` marker naming the callee and sites.
- **Pick-any copies:** a new row lands with a NEQ copy only under the four 2026-11-24 conditions (symeq to a landed HEAD copy, no fix on
  record, nothing else NEQ, booked in T3_PROPOSED.tsv) or the 2026-11-21 case (not leaf-referenced and bound at HEAD: debt, booked).
- **Header set:** NScript / CQ_* / CQR_* / CV_* / CScript* / CHeroBoastsScript / CExpression_FollowScript / CAIStateGroup_OpinionReactionRoot /
  CWorld / CThing* other than CThingBodyReorienter.h, add-only. Not yours: engine/CThingBodyReorienter.h, CCountedPointer.h,
  engine/CTCInventory*.h, engine/CTCIdleScheduler.h, engine/CAFile.h, engine/QuadricOptimiserTypes.h, engine/COptimisedPrimitive.h, engine/NPlayerGui_CStatBar.h (agent NFB10), `engine/CCreatureAction_*.h` / `engine/CCombatAction_*.h`,
  libpk/*. Request those in HEADER_REQUESTS.tsv. A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- A new or edited test prints exactly its row's payload / catalog PassPattern: `<addr>_TEST PASS` for a new row (as T1B6 / T1B7 landed).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Hand-back
As BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B10_bN`, prefix
`T1B10_`, run name `bN`), with the running files in `$A/` (NOTES.md with the count, RULINGS_NEEDED, NAME_FIXES, HEADER_REQUESTS,
DESCRIPTIVE_NAMES, HELD, DEBT, FLAGS). Hand each batch back in that form as soon as it passes its gates. Stop after about 20 rows graded or
when your context runs low. End with a short report: per batch, rows matched / held, header opt-ins (with macros), rulings needed, name fixes,
reloc_bindings lines added / deleted / respelt.
