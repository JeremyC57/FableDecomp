# Agent NFB3 (2026-12-08): account B's queued name fixes (acctB_b12a4, acctB_b12b6) and B's booked A-side debt

Account B queued these for account A in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` (lines tagged `acctB_b12a4`, `acctB_b12b5`,
`acctB_b12b6`) and in its 2026-12-08 entries of `docs/journal/2026-11/COORDINATION_LOG.md`. None holds a matched B row today, but B's
0x006B97E0 draft (not yet matched) will need the 0x006B9D90 spelling, so that item comes first.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** 0x006B97E0 is B's (its catalog label is B's to change
when it lands; do not relabel it). You change only A's landed rows, their selves, catalog labels and reloc_bindings lines. If a fix would
need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB3; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Shared worktree.** `$W` (FABLE_ROOT, at 5cc83c9a5f) is also agent T1B3's. It is strictly read-only for both of you: never write, build
  or `git` inside it; point every work directory (`LANDVERIFY_WORK`, sandboxes) under `$A`. Its manifest carries 30 uncommitted T1B3 lines:
  leave them.
- This brief and B's newest files are in the main checkout `/home/user/FableDecomp` (read-only for you):
  `rebuild/candidates/manual/pending/2026-12-08_b_authoring/006b97e0/NOTES.md` and `NAME_FIXES.tsv`, and the B records
  `rebuild/candidates/manual/batches/2026-12-08_landing_acctB_b12a4`, `_b12a5`, `_b12b5`, `_b12b6`.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3.4 GB free machine-wide. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (the respell / port method, the gates, the
   hand-back), `BRIEF_NFB1.md` and `README.md`.
2. The NFB1 landing record `batches/2026-12-08_landing_nfb1_c298/README.md` (a recent respell-by-port landing; rulings 1-7).
3. The tool kits: `$S/w23/agentNFB1/tools/`, `$S/w23/agentDEF59/tools/`, `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`.
   Copy what you use into `$A/tools/`. The shared gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity (no `__asm` / naked / `_emit`), shared headers with add-only opt-ins, exact
  PDB spellings (one PDB set is used as proven, noted), strict headers + strict leaf. One address keeps one name everywhere.
- **Header set (add-only):** `engine/CGameDefinitionManager.h`, `engine/CDefinitionManager.h`, `engine/CTCInventoryTrade.h`. Request any
  other header in HEADER_REQUESTS.tsv (agents NFB2 and T1B3 run at the same time: `engine/CSalSw*.h`, CCoda*, NScript / CQ_* / CV_* /
  CWorld / CThing* / CPlayerGui are theirs). A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the
  same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`getdef`** (acctB_b12b6): 0x006B9D90 is bound as `??$GetDef@$$CBVCFactionDef@@@CGameDefinitionManager@@QBE_NJAAV?$CDefPointer@...`;
   FableWin (0x01F3D3A0, one PDB set) gives `??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z`
   (a CDefinitionManager member template with a pointer parameter). Check Ego_r / Ego_d for a second source, find every landed row that
   emits the old spelling (census, as NFB1's VOICE_CASCADE_CENSUS), and port each so its object emits the FableWin spelling; respell the
   binding(s). Note whether other GetDef<T> instances share the same wrong class / reference form (list them; do not widen this run unless
   they block it).
2. **`trade`** (acctB_b12a4): 0x0059D9AD `?ResetTradeLists@CTCInventoryTrade@@QAEXXZ` → `?ResetInventoryTradeItems@CTCInventoryTrade@@QAEXXZ`
   (Ego_r + FableWin), the landed binder row 0x005A3436 and the manifest label; 0x00EE8390's catalog label `DoMission_OakValeRevisited` →
   the `OakVale` PDB name (relabel.tsv only; B landed the row).
3. **Only if context remains:** B's booked debt on A's rows: 0x00A15140 GetNextNeighbour onto the shared nav headers so it and B's 0x00A15890
   become one Option S unit (`landing_acctB_b12b6` README), and the vector<STB>::resize(n) copies B lists in 0x00D347B0 / 0x00D3A050
   (`landing_acctB_b12a5` README). Read both READMEs first; if either needs a B row, record it and stop.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/, head/, HEADERS/ (if any),
  EXPECTED_MOVES.tsv, evidence/, README.md.
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
  HELD.tsv, FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (columns `address old new run`, with a header line), the landing order.
- For every header you change, the ppid includer proof. List every reloc_bindings line a run deletes or respells.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
