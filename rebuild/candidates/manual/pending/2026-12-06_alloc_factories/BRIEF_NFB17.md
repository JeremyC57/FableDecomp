# Agent NFB17 (2026-12-09): `PRIORITY nfb17`, the NFB16 follow-ups on A's rows

Queue line `PRIORITY nfb17` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`; held folder
`rebuild/candidates/manual/pending/2026-12-09_nfb16_held/` (README, AGENT_DEBT.tsv, AGENT_FLAGS.tsv, AGENT_HELD.tsv, AGENT_RULINGS_NEEDED.tsv,
runs/longfind2 draft). All of it is A's landed rows, their selves, catalog labels and reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). R-NFB16-1 (B's 0x00C2CC60) is asked of B and the owner: leave it. If a fix needs a B row, write it in
RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB17; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit ba0073c239, which has every landing so far. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you.
- **Agent NFB18 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB18`: do not touch either. Its addresses are the SalSw wave
  (CSalVoice / CSalSw* / CSalOpenAL* / Coda rows, `pending/2026-12-08_nfb2_salsw_wave/*CLOSURE.tsv`, 0x00C5ACB0, the g_OpenAL family).
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.9 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. The NFB16 held folder above, and the records `batches/2026-12-08_landing_nfb16_{erase,pkctr1,pkctr2,longfind1}` (README, evidence/BINDERS.tsv
   in longfind1). Agent NFB16's work dir `$S/w23/agentNFB16/` (read only) has its tools, `runs/longfind2` and the partial census `x/lf/cen`.
2. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF59.md` (method, gates, hand-back), `BRIEF_NFB16.md` (the latest form).
3. The newest lines of `docs/pipeline/GOTCHAS.md`, especially: run_template never installs HEADERS/ (ship them under HEADERS/ with a ppid proof);
   symeq every gained `??_G` / `??_E`; RN564-2 condition 4 is a substring test; the lander compiles with the catalog's `CompilerFlags`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity; add-only opt-ins in shared headers, ppid proof per header; strict headers +
  strict leaf; exact PDB spellings (a one-PDB name is used as proven and noted); one address, one name everywhere: self, bindings, callers,
  catalog; STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3:** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Header set (add-only):** stlport/* (fable_containers.h / fable_map.h / fable_set.h), libpk/CSoundEventManager.h, libpk/PKCTRList.h /
  PKCTRRedblackTree.h, and the headers of any other A row your runs port. Not yours: the CSal* / Coda headers (NFB18), NScript / CQ_* / CScript*.
  A rename, a reorder of virtual declarations or a virtual-ness change goes to RULINGS_NEEDED.tsv first, unless it is an add-only opt-in whose
  default leaves every current includer byte-identical (ppid proof).
- **fold_list.tsv** is the coordinator's: propose lines in FOLD_LIST_ADDS.tsv with proof.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run; out-of-run witnesses go in HAND_TABLE_CHANGES.tsv.
  Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`longfind2`** (D-NFB16-4): finish NFB16's draft. Census every landed object that references the non-template
   `?find@?$_Rb_tree@...` spellings of the 14 longfind selves (0x00773790, the engine/CTargetingDef.h includers, and the rest), then port the
   binders so each self keeps one name. The 19 binder lines are in `batches/2026-12-08_landing_nfb16_longfind1/evidence/BINDERS.tsv`. Split into
   sub-runs of about 15 rows if the census is large; a table line is deleted only once no landed object references its spelling.
2. **`sndsys`** (F-NFB16-8): port 0x00C09380 (~CSoundSystem) onto libpk/CSoundEventManager.h so it calls `??1CSoundEventManager@@UAE@XZ`
   (0x00C13470) as the table line says, and the witness control reproduces.
3. **`setdtor`** (F-NFB16-1): 0x004AC8A0 / 0x00519F50, two byte-identical /O2 set<long> tree destructor copies with no references in retail,
   both on the made-up self `??1CRetailTree_erase004a9cb0@@QAE@XZ` (one name at two addresses). Find each one's owner (the class or compiland
   whose inline dtor retail emitted out of line: neighbouring rows, both PDBs, the compiland's other functions) and give each its own name.
   A best-evidence name needs a DESCRIPTIVE_NAMES line with its basis; hold an address you cannot place.
4. **If time remains:** F-NFB16-5 (the CCrimeSet members onto std::set<long>: 0x00639590 / 0x00638D70 erase, 0x0065CE56 / 0x0065C2D0 /
   0x0065A7A9 / 0x0065C146) and F-NFB16-3 (0x00AD9120's V?$less -> U?$less). R-NFB16-2 (0x00C46860) waits on the owner: do not port it.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv; rows/, tests/, orig/, head/,
  HEADERS/ (mirroring rebuild/include, with logs/ppid.txt); EXPECTED_MOVES.tsv (each `from` as the tracker reads it at `$W`), T3_PULL.tsv,
  CATALOG_CHANGES.tsv, evidence/ (symeq of every gained deleting destructor), README.md.
- Root files: NOTES.md (count + landing order); FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv; runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line). List every
  reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
