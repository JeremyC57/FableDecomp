# Agent NFB9 (2026-12-08): A's naming debt after NFB7 (ondiecd, the DeleteData family, 0x005CC091's binders)

None of these holds a B row today; they are A's own naming debt that NFB7 found (`batches/2026-12-08_landing_nfb7_deletedata` README and
AGENT_NAME_FIXES.tsv; `pending/2026-12-08_nfb7_ondiecd_held/`; queue line `PRIORITY nfb9`). **If account B's log asks for a naming change that
blocks one of its rows while you run, the coordinator may interrupt you for it.**

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). You change only A's landed rows, their selves,
catalog labels and reloc_bindings lines. If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB9; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT, at the commit that added this brief) is yours alone but strictly read-only: never write, build or run any git command
  inside it (not even read-only queries); export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout
  `/home/user/FableDecomp` is read-only for you; if a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
  `$W`'s manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- Agent T1B6 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentT1B6`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3.9 GB free machine-wide, two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB7.md`, `README.md`.
2. The NFB7 records `batches/2026-12-08_landing_nfb7_*` (README in `_deletedata`, AGENT_* files) and `pending/2026-12-08_nfb7_ondiecd_held/`.
3. The newest lines of `docs/pipeline/GOTCHAS.md` (landing nfb7: RESULTS.tsv `new` is each row's own full self symbol, never `unchanged`;
   a new test prints its row's catalog PassPattern from `rebuild/build_candidates.ps1`).
4. Tool kits: `$S/w23/agentNFB7/tools/`, `$S/w23/agentNFB8/tools/`, `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. The
   shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
- **Header set (add-only):** engine/CThingBodyReorienter.h (H-NFB7-1 granted), CCountedPointer.h, and the headers of the T classes your runs
  respell. Not yours: NScript / CQ_* / CV_* / CScript* / CWorld / CThing* other than CThingBodyReorienter.h / the six CCreatureAction_PlayerInteraction*
  and TavernGameMasterInteraction headers (agent T1B6); libpk/* (rulings R-NFB7-1..3 are open). Request those in HEADER_REQUESTS.tsv. A rename
  or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`ondiecd`**: 0x00668ED0 → `??$checked_delete@VCThingBodyReorienter@@@boost@@YIXPAVCThingBodyReorienter@@@Z` (FableWin 0x01DABC70, one
   PDB). Start from NFB7's held run (`pending/2026-12-08_nfb7_ondiecd_held/run_ondiecd`); add FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL to
   engine/CThingBodyReorienter.h (its evidence/H-NFB7-1/ form), regrade strict, and land the held delete `??1CTCMapwho@@QAE@XZ 00863790 00668ed0`
   with it if the gates hold.
2. **`deletedata2`**: the rest of the made-up OnDie / Destroy family NFB7 listed: 0x0048D890, 0x00A47040, 0x00AECBF0 (DeleteData<CPSCManager>
   per 0x00AEBE20's object), 0x00668E20 (DeleteData or checked_delete), and 0x009A72D0 `Reset<T>` (prove T). PDB spelling for each, port each row
   and every landed binder; say whether any is an ICF fold.
3. **`unsheathe2`**: the binders that still call 0x005CC091 by a wrong spelling (0x006DF970, 0x008CD820 / 0x008CDA30) onto
   `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ`; and 0x006FD040's binding `??1CSymbolMap@@QAE@XZ` (witness 0x00AF1600) onto its
   self `??1CSymbolMap@@UAE@XZ`.
4. **Only if context remains:** `PRIORITY nfb5` item 5: H-NFB3-2 (0x007713C0 onto shared headers) and the GetDef / PopCurrentSourceDef
   candidates 0x007719C0, 0x0056D0C0, 0x00771510.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/ (from the main checkout when it is
  newer), head/, HEADERS/ (mirroring rebuild/include), EXPECTED_MOVES.tsv, evidence/, README.md. Any T3_PORT_QUEUE line a run resolves goes in
  its T3_PULL.tsv (exact line).
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order. List every reloc_bindings line a
  run deletes or respells.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
