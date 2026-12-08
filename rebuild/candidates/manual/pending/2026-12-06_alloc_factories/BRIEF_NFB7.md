# Agent NFB7 (2026-12-08): the naming follow-ups of NFB3 and NFB5 (made-up `OnDie` selves, libpk binders, GetDef candidates)

None of these holds a B row today; they are A's own naming debt that NFB3 and NFB5 found (`batches/2026-12-08_landing_nfb5_dd6baa70` README
"Open" and AGENT_NAME_FIXES.tsv; `batches/2026-12-08_landing_nfb3_trade` README "Open"; queue lines `PRIORITY nfb7`, `PRIORITY nfb5`,
`PRIORITY t1b5`'s 0x005CC091). **If account B's log asks for a naming change that blocks one of its rows while you run, the coordinator may
interrupt you for it.**

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). You change only A's landed rows, their selves,
catalog labels and reloc_bindings lines. If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB7; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT, at 06cb20ecd1) is yours alone but strictly read-only: never write, build or run any git command inside it (not even
  read-only queries); export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout `/home/user/FableDecomp` is
  read-only for you; if a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3 GB free machine-wide, two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB3.md`, `BRIEF_NFB5.md`, `README.md`.
2. The NFB3 and NFB5 records `batches/2026-12-08_landing_nfb3_{trade,getdef}`, `batches/2026-12-08_landing_nfb5_{dd6baa70,drift,crc,ramp}` (+ AGENT_*).
3. Tool kits: `$S/w23/agentNFB5/tools/`, `$S/w23/agentNFB3/tools/`, `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. The shared
   gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
  A name with no PDB source (libpk has none) takes a `DESCRIPTIVE_NAMES.tsv` line with its basis, in the spelling B's draft uses.
- **Header set (add-only):** the headers of the classes your runs respell (CCountedPointer and its T classes, libpk/*, engine/CDefinitionManager.h /
  CGameDefinitionManager.h, the CCreatureAction_UnsheatheItemFromInventory header). Not yours: NScript / CQ_* / CV_* / CScript* / CWorld /
  CThing* / CPlayerGui / OpinionReactionRoot / CQ_FireHeartScript (agent T1B5); request H-NFB3-1's CQ_FireHeartScript.h change instead. Request those in HEADER_REQUESTS.tsv. A rename or a change to
  virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`deletedata`**: 0x007A4120, 0x007F3F00, 0x009A73B0, landed with the made-up `OnDie` self spelling, are PDB-proven
   `CCountedPointer<T>::DeleteData` instances (AGENT_NAME_FIXES.tsv of landing_nfb5_dd6baa70): port each row and its binders onto its PDB
   spelling (decide T from Ego_r / FableWin; say whether any is an ICF fold).
2. **`ondie`**: 0x00668ED0, 0x00676720, 0x00AECCA0 share that made-up spelling with no known name. Search the PDB name sets (Ego_r, FableWin,
   `ghidra_out/egod_carved_names.tsv`), FSE and EgoCore by size, callers and vtable slot; land the proven name, else a best-evidence descriptive
   name in retail style with its `descriptive_names` line (owner 2026-11-25). One address, one name.
3. **`libpk`**: 0x00C3A950's two other bound spellings (witnesses c3a970, c38cd0), 0x00C25FF0 bound as `?Transfer@CTarget_00c118e0@...` (witness
   c118e0), the 0x00C38600 self and libpk/CAudioParamBlock.h's void* slot parameters.
4. **`unsheathe`**: 0x005CC091 `??1CAggregate_005cc091@@QAE@XZ` → `??1CCreatureAction_UnsheatheItemFromInventory@@UAE@XZ` (Ego_r 0x0051C4F0 +
   FableWin 0x01D8BFA0).
5. **Only if context remains:** `PRIORITY nfb5`'s H-NFB3-2 (0x007713C0 onto shared headers) and the GetDef / PopCurrentSourceDef candidates
   0x007719C0, 0x0056D0C0, 0x00771510. Not R-NFB3-3 (a header rename) and not D-NFB3-3 (B decides R-NFB3-4).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/ (from the main checkout when it is
  newer), head/, HEADERS/ (if any), EXPECTED_MOVES.tsv, evidence/, README.md.
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order. List every reloc_bindings line a
  run deletes or respells.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
