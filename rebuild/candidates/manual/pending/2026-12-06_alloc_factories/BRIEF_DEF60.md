# Agent DEF60 (2026-12-08): `PRIORITY def60`, account B's two binding questions first, then A's CTCInventory / c298 / CTCIdleScheduler debt

Queue lines `PRIORITY def60` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All are A's landed rows, their selves and their bindings.
**If account B's log asks for a naming change that blocks one of its rows while you run, the coordinator may interrupt you for it.**

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). You change only A's landed rows, their selves,
catalog labels and reloc_bindings lines. If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF60; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT, at the commit that added this brief) is yours alone but strictly read-only: never write, build or run any git command
  inside it (not even read-only queries); export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout
  `/home/user/FableDecomp` is read-only for you; if a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
  `$W`'s manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- Agent T1B7 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentT1B7`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3 GB free machine-wide, two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB9.md`, `README.md`.
2. The `PRIORITY def60` queue lines and the records they cite: `batches/2026-12-08_landing_def59_cb` (README, AGENT_HELD.tsv, AGENT_NAME_FIXES.tsv),
   `batches/2026-12-08_landing_def57_tc` and `_def58_ca` (DERIVED_TABLE_CHANGES_held.tsv), `batches/2026-12-08_landing_nfb1_c298/AGENT_NAME_FIXES.tsv`,
   B's `batches/2026-12-08_landing_acctB_b12b4/RULING_QUESTION_00409730.md` ("Other points for the landing"; the queue line's
   `pending/.../BLOCKED.md` path is stale), and NFB9's `batches/2026-12-08_landing_nfb9_inv581` (the engine/CTCInventory.h complete-class recipe).
3. The newest lines of `docs/pipeline/GOTCHAS.md` (RESULTS.tsv `new` is each row's own full self symbol, never `unchanged`; a new test prints its
   row's catalog PassPattern; a table line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv, not TABLE_CHANGES.tsv).
4. Tool kits: `$S/w23/agentNFB9/tools/`, `$S/w23/agentDEF59/tools/` (if present), `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`.
   The shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
- **Header set (add-only):** engine/CTCInventory.h, engine/CTCIdleScheduler.h, engine/CAFile.h, the CArray / CHandleBasedMemoryPool headers
  your runs need, and the headers of any other A row your runs port. Not yours: NScript / CQ_* / CV_* / CScript* / CWorld / CThing* (agent T1B7),
  `engine/CCreatureAction_*.h` / `engine/CCombatAction_*.h` (account B), libpk/* (rulings R-NFB7-1..3 open), the CSalSw* / Coda headers (nfb6).
  Request those in HEADER_REQUESTS.tsv. A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs), never edit it.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witness a row of the run; a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`bq409` (B's questions, answers only unless a fix is in scope):** (a) `??0?$CArray@D@@QAE@I@Z` bound to 0x00410F30, whose landed self is
   `vector<signed char>(n)` (77 bytes) while B's copy is the 19-byte `CArray<char>(n)` wrapper: find the retail address of that wrapper (bytes +
   PDB order), then delete or respell the wrong binding and port its landed binders; (b) `??1CAFile@@UAE@XZ` reaching the folded body 0x0099A300:
   prove the ICF fold (FableWin / Ego_r) and hand back the fold_list.tsv line in FOLD_LIST_ADDS.tsv. Write the answers in `$A/B_ANSWERS.md`.
2. **`inv`**: the CTCInventory self flips 0x00582944 / 0x005907A6 / 0x00591E5E / 0x00591E8C to their PDB UAE spellings (OnCreate /
   ConstructScreen / ConstructScreenPC / GlobalUpdate), ported onto engine/CTCInventory.h, then the 4 held derived slot lines.
3. **`c298`**: 0x00C28E50 `_Xlen` self public QBE -> the protected IBE spelling already bound; 0x00C28FC0's made-up `?fill_ENavigatorType@@...` self ->
   the bound `??$fill@PAPAVCHeader@...` spelling (prove the ICF question both ways first: one name per address).
4. **`idle`**: 0x004E1566 `GetInterfaceType@CTCIdleScheduler` (vftable slot 21): a new row if it matches, then the held derived slot line.
5. **Only if context remains:** "rest of def58" (the iterator selves 0x004293DB..0x005CBF58, distance selves 0x0042A8BD / 0x004753B1).
   Not the Q59-2 line (0x00616580 / 0x0075D8B0 / 0x00B2EB20): it waits on the owner.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv (out-of-run witnesses only), relabel.tsv, rows/,
  tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include), EXPECTED_MOVES.tsv, evidence/, README.md.
  Any T3_PORT_QUEUE line a run resolves goes in its T3_PULL.tsv (exact line). A new row (item 4) goes as BRIEF_T1B1's batch form instead.
- Root files: NOTES.md (with the count), B_ANSWERS.md, FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order.
  List every reloc_bindings line a run deletes or respells.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), the answers to B, rulings needed.
