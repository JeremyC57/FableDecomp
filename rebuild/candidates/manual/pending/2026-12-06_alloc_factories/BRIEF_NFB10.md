# Agent NFB10 (2026-12-08): account B's Quadric name requests (acctB_b12ab8) and B's 0x00645CE9 recheck

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace". B landed 0x00ACCBF0 COptimisedPrimitive::PerformSubContraction (`batches/2026-12-08_landing_acctB_b12ab8`) and queued
seven name lines on A's landed rows under the tag `acctB_b12ab8` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. 0x00ACCBF0 keeps
same-TU strong copies of 0x00AC6E80 / 0x00AC6F50 as R3 debt until A's selves carry the PDB spellings.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed 0x00ACCBF0 / 0x00645853 /
0x0048E0A2. You change only A's landed rows, their selves, catalog labels and reloc_bindings lines. If a fix would need a B row, record it in
RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB10; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT, at the commit that added this brief) is yours alone but strictly read-only: never write, build or run any git command
  inside it (not even read-only queries); export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout
  `/home/user/FableDecomp` is read-only for you; if a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
  `$W`'s manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- Agent T1B9 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentT1B9`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3 GB free machine-wide, two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB9.md`, `BRIEF_DEF60.md`, `README.md`.
2. B's record `batches/2026-12-08_landing_acctB_b12ab8/` (README, NOTES_00accbf0.md, NAME_FIXES_00accbf0.tsv, HEADERS_00accbf0.md,
   NOTES_00645853.md, HEADERS_00645853.md) and the `acctB_b12ab8` queue lines; B's 2026-12-08 entries in `docs/journal/2026-11/COORDINATION_LOG.md`.
3. Recent A records: `batches/2026-12-08_landing_nfb9_dd2_ci` and `batches/2026-12-08_landing_def60_inv` (READMEs, AGENT_* files).
4. The newest lines of `docs/pipeline/GOTCHAS.md` (RESULTS.tsv `new` is each row's own full self symbol; a new test prints its row's catalog
   PassPattern; a table line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv).
5. Tool kits: `$S/w23/agentDEF60/tools/` (its payload builder reads a `// Toolset:` line), `$S/w23/agentNFB9/tools/`,
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. The shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
  STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **Header set (add-only):** engine/QuadricOptimiserTypes.h, engine/COptimisedPrimitive.h (B just added opt-ins there: never rename or remove one),
  the headers of the Quadric classes your runs port, engine/NPlayerGui_CStatBar.h (item 3 only). Not yours: NScript / CQ_* / CV_* / CScript* /
  CWorld / CThing* (agent T1B9), CCountedPointer.h, libpk/*, engine/CCreatureAction_*.h / CCombatAction_*.h. Request those in HEADER_REQUESTS.tsv.
  A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs), never edit it.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witness a row of the run; a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`quad`** (acctB_b12ab8, the six respells): A's landed selves
   - 0x00AC7FC0 `?Contains@CResourceIndex_00ac7fc0@@...` -> `?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z`;
   - 0x00AD4A00 -> `??1CIndexList@QuadricOptimiserInternals@@QAE@XZ` (one PDB);
   - 0x00AD3900 (landed as the made-up `?CTCCarryable_OnKill@@...`) -> `?Clear@CIndexList@QuadricOptimiserInternals@@QAEXXZ` (one PDB);
   - 0x00AC6F50 `?RemapIndex@COptimisedFace@@QAEXJJ@Z` -> `?RemapIndex@COptimisedFace@QuadricOptimiserInternals@@QAEXKK@Z`;
   - 0x00AD1FC0 and 0x00AD64C0: the selves already carry the PDB / STLport spelling; respell the landed bindings that still use local-model
     spellings (e.g. `??4CContractionReference@QuadricOptimiserInternals@X_00aca450@@...`).
   Port each row onto the shared Quadric headers (no local models where a header exists) and every landed binder, so each address keeps one
   name. Check each name against both PDB sets yourself (B's evidence is in NAME_FIXES_00accbf0.tsv). Say which of B's R3 debt copies in
   0x00ACCBF0 clear once your run lands (0x00AC6E80 / 0x00AC6F50); B re-lands its own row.
2. **`find2580`** (the 0x00AD2580 SPLIT): two byte-identical find() bodies are folded at one address. The landed leaf is the set<unsigned long>
   const find; B's 0x00ACCBF0 binds map<unsigned long, CContractionReference>::find there. Prove the fold both ways (bytes, both PDBs, retail
   callers) and hand back the fold_list.tsv line in FOLD_LIST_ADDS.tsv (kept = the spelling the evidence favours; say why). No row change
   unless the evidence shows the landed self is the wrong one.
3. **`statbar2`** (B's note): A's landed 0x00645CE9 `CStatBar::DrawStatBox` sets `optimize("y", off)`, which B says the TU's biased frame
   contradicts (B12B, same TU as B's 0x00645853; NOTES_00645853.md). Recheck it: if a plain form (no pragma, or the owner's size-pragma ruling
   recorded in EXTRA_RULES today) matches, port it; else record why the pragma stays.
4. **Only if context remains:** `PRIORITY nfb9b` (NAME_FIXES_QUEUE.tsv): the four QAE CSymbolMap dtor binders 0x006F9BE0 / 0x006FD330 /
   0x006FD400 / 0x00AF2160 onto engine/CSymbolMap.h.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv (out-of-run witnesses only), relabel.tsv, rows/,
  tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include), EXPECTED_MOVES.tsv, evidence/, README.md
  (which B request it serves). Any T3_PORT_QUEUE line a run resolves goes in its T3_PULL.tsv (exact line). Catalog flag / toolset changes go in
  CATALOG_CHANGES.tsv (the coordinator applies them between pre and land).
- Root files: NOTES.md (with the count), FOLD_LIST_ADDS.tsv, B_ANSWERS.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order.
  List every reloc_bindings line a run deletes or respells.
- End with a short report: per run, rows respelt / held, which B request it serves, header opt-ins (with macros), rulings needed.
