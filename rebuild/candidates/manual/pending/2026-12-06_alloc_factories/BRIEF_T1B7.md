# Agent T1B7 (2026-12-08): tier 1b after T1B6 (0x00DC0FF0's pick-any proof, then the larger script rows)

You replace agent T1B6. Its run p62a180 and row 0x00EBF390 landed (`batches/2026-12-08_landing_t1b6_p62a180` README, AGENT_NOTES.md with its
recipes, including the generated-script form). Its two matched rows are held at `pending/2026-12-08_t1b6_held/` (README with the rulings):
b1 0x0062A180 is the coordinator's (it lands after agent NFB9's 0x00581D8E respell; do not touch it). The 24 still unlanded rows are
`T1B7_ROWS.tsv` in this folder. Queue line: `PRIORITY t1b7`.

**Do these first, in order:**
1. **b3 (0x00DC0FF0, matched, held on R6-1):** its object emits 5 cut-scene COMDAT copies that differ from retail (MovieBase dtor,
   ReleaseData, the pair dtor, _M_erase, clear; `pending/2026-12-08_t1b6_held/b3/pk_00dc0ff0.tsv`). Read EXTRA_RULES "2026-11-24 advisor
   decision ... a new row whose leaf calls a NEQ copy identical to one already landed" and the T1B5 b1 record
   (`batches/2026-12-08_landing_t1b5_b1`: logs/SYMEQ.txt, probes/, the T3 lines it booked). For each copy prove with `coordinator/symeq.py`
   whether it is object-identical to a landed HEAD copy (emitters 0x00D321C0, 0x00D32630, 0x00D6D670, 0x00D8BCD0, 0x00D647F0); for any copy
   with no identical landed copy, look for a form that makes it EQ without moving the leaf. Hand b3 back only when all four conditions hold
   (with the `// Pick-any:` note and the T3_PROPOSED.tsv lines it needs), else record exactly which condition fails.
2. **The larger rows**, smallest first, from 0x00ED2BB0 (T1B6 surveyed it). Leave 0x0062CBB0, 0x0062D190, 0x00EEA240, 0x00E200B0, 0x00985A60,
   0x00986830, 0x0052AD00 held (records in `pending/2026-12-08_t1b3_held`).

**Owner (2026-12-08):** account B (branch `FullDecomp-B`) works the remaining `UNMATCHED_ROWS.tsv` rows. **Never touch an address that is
in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** None of your rows is. If a fix would need such an address, hold the row and record it in
RULINGS_NEEDED.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentT1B7; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- `$W` (at the commit that added this brief) is yours alone but read-only: never write, build or run any git command inside it; run Python
  with `-B`; every work directory under `$A`. Its manifest carries the unlanded tier-1b rows as an uncommitted local addition: leave it.
- Agent NFB9 runs at the same time in `$S/w23/wt_T1B2` / `$S/w23/agentNFB9`: do not touch either.
- T1B1..T1B6's workspaces (`$S/w23/agentT1B1/` .. `$S/w23/agentT1B6/`) stay on disk. Read them only.
- **Disk is tight** (a few GB free machine-wide). Delete each grade directory once its batch is recorded; never copy the worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_T1B1.md`, `BRIEF_T1B5.md`, `BRIEF_T1B6.md` (method, grade command, hand-back) and `README.md`.
2. `pending/2026-12-08_t1b6_held/` and the T1B5 / T1B6 landing records.
3. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md` (AUTH30, 2026-11-21, 2026-11-24) and the newest lines of
   `docs/pipeline/GOTCHAS.md`.

## Rules
- Everything in BRIEF_T1B1's "Rules": byte purity, shared headers with add-only opt-ins (hdrcheck2 `=same` for every existing macro; ppid
  proof per header), exact PDB names (one PDB set used as proven, noted), strict headers + strict leaf, inferred statements in DEBT.tsv.
- **Header set:** as BRIEF_T1B5 (NScript / CQ_* / CQR_* / CV_* / CScript* / CHeroBoastsScript / CExpression_FollowScript /
  CAIStateGroup_OpinionReactionRoot / CWorld / CThing* other than CThingBodyReorienter.h, add-only). Not yours: engine/CThingBodyReorienter.h,
  CCountedPointer.h, engine/CTCInventory*.h (agent NFB9), `engine/CCreatureAction_*.h` / `engine/CCombatAction_*.h`, libpk/*. Request those in
  HEADER_REQUESTS.tsv. A rename or a change to virtual-ness in any shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), and never an add that is already in reloc_bindings.tsv (check first).
- A new or edited test prints exactly its row's catalog PassPattern (rebuild/build_candidates.ps1; `OK_<addr>` for a new row).
- **Landing marker:** every grade waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Hand-back
As BRIEF_T1B1 (per batch `$A/batches/bN/`, oracle `python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv T1B7_bN`, prefix
`T1B7_`, run name `bN`; b3's proof goes in `$A/batches/b3/` under oracle `T1B7_b3`), with the running files in `$A/` (NOTES.md with the count,
RULINGS_NEEDED, NAME_FIXES, HEADER_REQUESTS, DESCRIPTIVE_NAMES, HELD, DEBT, FLAGS). Stop after about 20 rows graded or when your context runs
low. End with a short report: per batch, rows matched / held, header opt-ins (with macros), rulings needed, name fixes, reloc_bindings lines
added / deleted / respelt.
