# Agent NFB1 (2026-12-08): the naming fixes that hold account B's rows

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace". You are that agent. Every item below holds a B row that already matches. B lands each held row once its item
lands, so hand each item back as soon as it passes its gates, one run per item.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** B's held rows (0x00C298D0 and its catch blocks
0x00C29A30 / 0x00C29A3C, 0x00C5B7C0, 0x0082AFA0) are B's: you change only A's landed callees, their selves, catalog labels and reloc_bindings
lines. If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB1; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Shared worktree.** Disk is too tight for a third worktree, so `$W` (FABLE_ROOT) is agent BEH69's worktree. It is strictly read-only for
  both of you: never write, build or `git` inside it; point every work directory (`LANDVERIFY_WORK`, sandboxes) under `$A`.
- `$W` is at fd4ade2476. B's newest files are only in the main checkout `/home/user/FableDecomp` (read-only for you):
  `rebuild/candidates/manual/pending/2026-12-08_b_authoring/00c298d0/READY.md` and `NAME_FIXES.tsv`, `.../00c5b7c0/NAME_FIXES.tsv` and
  `NOTES.md`, the `acctB_c298` lines of `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`, and B's 2026-12-08 entries in
  `docs/journal/2026-11/COORDINATION_LOG.md` and GOTCHAS (the VS 2003 toolset view line).
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 4 GB free machine-wide. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (the respell / port method, the gates, the hand-back) and `README.md`.
2. `rebuild/candidates/manual/batches/2026-12-08_landing_def59_cb/README.md` and its `q_b0082afa0/README.md` (item 3's evidence so far).
3. The tool kits: `$S/w23/agentDEF59/tools/` and `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. Copy what you use into
   `$A/tools/`. The shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity (no `__asm` / naked / `_emit`), shared headers with add-only opt-ins, exact
  PDB spellings (one PDB set is used as proven; an SDK name takes a `descriptive_names` line with its basis), strict headers + strict leaf.
- **Header set:** `engine/CSalSw*.h` (add-only) and, for item 1, none (the callees are STL instantiations). The NScript / CQ_* / CV_* /
  CScript* / CWorld / NCreatureMode / CLevelScriptNoMasterBase headers belong to agents T1B1 and BEH69; the DEF lane's to nobody now but
  request rather than edit them. A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target) (a duplicate pair makes apply_table refuse the whole table).
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Scope, in order (one run each)
1. **`acctB_c298`** (holds 0x00C298D0 + 0x00C29A30 / 0x00C29A3C): respell 0x00C28DC0 `_Xlen` and 0x00C29840 `_Ufill` to the protected
   spellings, 0x00C28FA0 to `std::fill`, 0x00C29340 to `std::_Uninit_copy`, exactly as the queue lines give them, by porting each landed
   row (and its binders) so its object emits that symbol. Check each against the genuine VS 2003 headers (`$S/sdk/vs2003/include`, SHA-1
   `tools/decomp_pipeline/libsig/vs2003_include.sha1`) and say which toolset each landed row needs; if a row only matches on the VS 2003
   view, that is item 1b's marker.
   - **1b, the toolset marker** (READY.md item 2): design `Compiler = 'rtm-vs2003'` for the catalog, honoured wherever `qfe4035` is
     (`verify_and_land.py`, `reloc_audit.py`, `reloc_rename.py`, `retype_landed.py`, the `--recheck-landed` path, build_candidates.ps1's
     reader). Work on copies under `$A/tools_patch/`, test that a `qfe4035` row and a default row regrade unchanged and that a marked row
     selects the view, and hand back a unified diff (`MARKER.patch`) plus the test log. The coordinator applies it in its own `tools:` commit.
2. **The six CSalSwBaseVoice / CSalSwFilter respellings** (holds 0x00C5B7C0; `00c5b7c0/NAME_FIXES.tsv`): 0x00C5B480, 0x00C5B300,
   0x00C5AF50, 0x00C5AFC0 onto `engine/CSalSwBaseVoice.h`, 0x00C6BAE0 / 0x00C6B9D0 onto `engine/CSalSwFilter.h`. The source is the GameCODA
   SDK (one source), so each takes a `descriptive_names` line with its basis unless a PDB set also has it.
3. **A proven spelling for 0x00B2EB20** (the second byte-identical set<long>::find copy; its self and the 0x00B2D9F0 binding), which clears
   0x0082AFA0's RELOC_CONFLICT without ruling Q59-2. Start from q_b0082afa0 (best evidence `find<unsigned long>`: FableWin's UpdateDiskCache
   key graphic_index is unsigned long; two 0x00B2D9F0 variants did not match). If no spelling can be proven, hand back the best-evidence
   name as a descriptive line with its basis and say so.
4. Only if context remains: nothing else. Do not start `acctB_b12b` / `acctB_b12b2` (agent BEH69 has them).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/, head/, HEADERS/ (if any),
  EXPECTED_MOVES.tsv, evidence/, README.md (which B row it frees).
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
  HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (columns `address old new run`, with a header line), the landing order.
- List every reloc_bindings line a run deletes or respells.
- End with a short report: per run, rows respelt / held, which B row it frees, header opt-ins (with macros), rulings needed.
