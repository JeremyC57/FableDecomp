# Agent NFB11 (2026-12-08): account B's acctB_b12b11 requests, then A's naming leftovers `PRIORITY nfb11`, then `PRIORITY def61` (F60-4 first), then `PRIORITY nfb9b`

Queue lines `PRIORITY nfb11`, `PRIORITY def61`, `PRIORITY nfb9b` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All are A's landed rows,
their selves and their bindings. **If account B's log asks for a naming change that blocks one of its rows while you run, the coordinator may
interrupt you for it.**

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows (B-authored
records `batches/*_landing_acctB_*`). You change only A's landed rows, their selves, catalog labels and reloc_bindings lines. If a fix would need
a B row, record it in RULINGS_NEEDED.tsv and move on. The two DEF60 runs held for B (`pending/2026-12-08_def60_held`, R60-1 / R60-2) and the Q59-2
line (0x00616580 / 0x0075D8B0 / 0x00B2EB20, owner) are not yours.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB11; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT, at the commit that added this brief) is yours alone but strictly read-only: never write, build or run any git command
  inside it (not even read-only queries); export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout
  `/home/user/FableDecomp` is read-only for you; if a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
  `$W`'s manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- Agent C2B (c2.dll research, Fable) runs at the same time in `$S/w23/wt_T1B2` / `$S/w23/agentC2B`: do not touch either. T1B10 has finished.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 3.5 GB free machine-wide, two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB9.md`, `BRIEF_DEF60.md`, `BRIEF_NFB10.md`, `README.md`.
2. The records the queue lines cite: `batches/2026-12-08_landing_nfb10_quad` (README, AGENT_NAME_FIXES.tsv, AGENT_DEBT.tsv D-NFB10-2 / -3,
   AGENT_FLAGS.tsv F-NFB10-6), `batches/2026-12-08_landing_def60_inv` (README, AGENT_FLAGS.tsv F60-4, AGENT_DEBT.tsv D60-5 / D60-6),
   `batches/2026-12-08_landing_def59_cb/AGENT_HELD.tsv`, `batches/2026-12-08_landing_nfb9_dd2_ci` (README, AGENT_HELD.tsv, AGENT_NAME_FIXES.tsv).
3. The newest lines of `docs/pipeline/GOTCHAS.md` (RESULTS.tsv `new` is each row's own full self symbol; a new test prints its row's catalog
   PassPattern; a table line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv; catalog changes go in CATALOG_CHANGES.tsv).
4. Tool kits: `$S/w23/agentNFB10/tools/` (newest; gates.sh needs runwork/<run>_work/leaves.txt from each row's `// Leaf:` line),
   `$S/w23/agentDEF60/tools/`, `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. The shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
  STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **Header set (add-only):** engine/CTCShapeManager.h / NShape_*.h (B added opt-ins there today: never rename or remove one), the CAmbientCube header, engine/QuadricOptimiserTypes.h, engine/COptimisedPrimitive.h (B's opt-ins there: never rename or remove one),
  engine/CSymbolMap.h, engine/CInventoryDef.h, engine/CTCInventory*.h, the navigator / fill headers your F60-4 rows need, and the headers of any
  other A row your runs port. Not yours: NScript / CQ_* / CV_* / CScript* / CWorld / CThing* (the tier-1b lane), CCountedPointer.h, libpk/*,
  engine/CCreatureAction_*.h / CCombatAction_*.h. Request those in HEADER_REQUESTS.tsv. A rename or a change to virtual-ness in a shared header
  goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs), never edit it.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witness a row of the run; a duplicate pair makes apply_table refuse the whole table.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
0. **`shape` first (account B's requests, owner: naming that blocks B is a priority):**
   - queue lines `acctB_b12b11`: 0x00762580 self `?AddNewShape@CTCShapeManager@@QAEXUCShapePointer@@@Z` -> the PDB
     `?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z` (Ego_r 0x00773620 + FableWin 0x025D7FD0), ported with its binders;
     0x013BAD94 `g_CStatic_0099ec30_013bad94` -> `` `anonymous namespace'::LEGACY_SHAPE_TYPE `` (CCharString; static-init row 0x0121EE70). B's
     evidence is in `batches/2026-12-08_landing_acctB_b12b11` (README, NAME_FIXES_00762620.tsv). CCountedPointer.h is not yours: if the port
     needs an opt-in there, request it in HEADER_REQUESTS.tsv and hand back what you can.
   - 0x00C461E0 (B's parked row, `pending/2026-12-08_b_authoring/00c461e0/NAME_FIXES.tsv`): A's landed caller 0x00C36430 binds it as
     `?Init@CAmbientCube@@QAEXJPAX@Z`, but the body is a trilinear interpolation over (const C3DVector&, float). Search every name source
     (both PDBs, Ego_d carved names, FSE, EgoCore) for CAmbientCube's real member; respell 0x00C36430's call / binding to it, or to B's
     descriptive `?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z` if nothing is found (DESCRIPTIVE_NAMES.tsv line with its basis).
     Never edit B's row or draft.
1. **`tree6140`** (`PRIORITY nfb11`): 0x00AD6140's self -> the STLport map<ul,CCR> tree `??4?$_Rb_tree@K...QAEAAV01@ABV01@@Z` (map::operator= is
   the forwarder 0x00AD64A0; prove it both ways, both PDBs); port 0x00AD7050 COptimisedVertex::operator= onto stlport/fable_map.h so it binds
   that spelling (D-NFB10-3); delete the bindings that leave 0x00AD6140 with more than one spelling. List the self_symbols `leaf_given` widening
   for 0x00AD1FC0 / 0x00AC6E80 (F-NFB10-6) in the run's README as exact before / after lines for the coordinator.
2. **`fillnav`** (`PRIORITY def61`, F60-4): the 11 landed rows whose self is the made-up `?fill_ENavigatorType@@...`: give each its retail
   identity (bytes, callers, both PDBs; STLport `fill` instances take the repo's spelling). Prove the fold question both ways for each body (one
   name per address). Split into several runs if the rows fall into independent groups.
3. **`def58it`** (`PRIORITY def61`): the iterator selves 0x004293DB..0x005CBF58 and the distance selves 0x0042A8BD / 0x004753B1
   (landing_def59_cb AGENT_HELD.tsv).
4. **Only if context remains:** `PRIORITY nfb9b`: the four QAE CSymbolMap dtor binders 0x006F9BE0 / 0x006FD330 / 0x006FD400 / 0x00AF2160 onto
   engine/CSymbolMap.h (each carries its own local CSymbolMap / CArray / CBankFile models, so each is a full row port), then the
   `??1CSymbolMap@@QAE@XZ 006fd040` delete. D60-5 / D60-6 only after that.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv (out-of-run witnesses only), relabel.tsv, rows/,
  tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include), EXPECTED_MOVES.tsv, evidence/, README.md.
  Any T3_PORT_QUEUE line a run resolves goes in its T3_PULL.tsv (exact line). Catalog flag / toolset changes go in CATALOG_CHANGES.tsv.
  descriptive_names.tsv removes go in DESCRIPTIVE_REMOVES.tsv.
- Root files: NOTES.md (with the count), FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order.
  List every reloc_bindings line a run deletes or respells.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
