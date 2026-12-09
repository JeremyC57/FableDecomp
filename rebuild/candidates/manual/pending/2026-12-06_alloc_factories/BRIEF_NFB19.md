# Agent NFB19 (2026-12-09): `PRIORITY nfb6`, the SalSw wave (resume after NFB18)

Queue lines `PRIORITY nfb6` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. The wave's home is
`rebuild/candidates/manual/pending/2026-12-08_nfb2_salsw_wave/` (README with rulings R-NFB2-1..3 and R-NFB4-1..4, AGENT_CLOSURE.tsv,
nfb4/ with the stage resume point `nfb4/stage/README.md`). Everything in the closure is A's landed rows, their selves, catalog labels and
reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). B's 0x00C5B7C0, 0x00C724F0, 0x00C71E10 / 0x00C71E90 are users only: regrade them read-only at the end, never port.
If a fix needs a B row, write it in RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB19; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit cbf7f3fdea, which has every landing so far. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you.
- **Agent NFB17 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentNFB17`: do not touch either. Its addresses are STLport tree finds
  and their binders, 0x004AC8A0 / 0x00519F50, 0x00C09380 (~CSoundSystem) and 0x00C46860. Its headers are stlport/* and libpk/CSoundEventManager.h.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.9 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a step is recorded.

## Read
1. The wave folder `pending/2026-12-08_nfb2_salsw_wave/`: README.md (rulings R-NFB2-1..3, R-NFB4-1..4, and the NFB18 section with
   R-NFB18-1), AGENT_CLOSURE.tsv, nfb4/AGENT_CLOSURE.tsv, and all of `nfb18/` (AGENT_NOTES.md, stage/README.md = your resume point,
   stage/HEADERS (the staged R-NFB4-1 opt-in in engine/CSalVoice.h), stage/DESCRIPTIVE_NAMES_STAGED.tsv, evidence/ (CUTS, REFGRAPH, VTABLE_*)).
   Agent NFB18's work dir `$S/w23/agentNFB18/` (read only) has its tools (`tools/`: xrefs.py, refgraph.py, cuts.py, vttab.py, sdkcmp.py,
   trkrun3.sh, ppid.sh) and runwork; copy the tools into `$A/tools` and repoint them.
2. `pending/2026-12-08_nfb13_held/` (H-NFB13-1, the g_OpenAL family off CSalOpenAL, AGENT_HELD.tsv) and the `land1115gb` lines of
   `naming/NAME_FIXES_QUEUE.tsv` (0x00C5ACB0 is `?CalcParams@CSalSwBaseVoice@@AAEXPBVCCodaSource@@_J@Z` there; the landed self is ScheduleSound).
3. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF59.md` (method, gates, hand-back), `BRIEF_NFB18.md`.
4. Records: `batches/2026-12-09_landing_nfb18_slotleaf` (README: why 11 rows were held once), `batches/2026-12-08_landing_nfb4_voice0`.
5. The newest lines of `docs/pipeline/GOTCHAS.md`, especially: a test's `// Pass:` string must equal the catalog PassPattern of its row
   (build_candidates.ps1) or ship a CATALOG_CHANGES line for it (nfb18_slotleaf); run_template never installs HEADERS/; ship HEADERS/*.h
   only (logs outside HEADERS/); symeq every gained `??_G` / `??_E`; a run Leaf / RESULTS spelling in an anonymous namespace stops at `?A0x`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity; add-only opt-ins in shared headers, ppid proof per header; strict headers +
  strict leaf; exact PDB spellings (a one-PDB name is used as proven and noted); SDK names (GameCODA) are one-source names and take a
  DESCRIPTIVE_NAMES line; one address, one name everywhere: self, bindings, callers, catalog.
- **The rulings are decided; apply them, do not reopen them.** R-NFB2-1 (one name per address, no alias lines), R-NFB2-2 (forced self
  flips accepted), R-NFB4-1 (retail slot order as an add-only opt-in in engine/CSalVoice.h; pin moved asserts with `lane_merge/pin_asserts.py`),
  R-NFB4-2 (a unit lands alone only on a cut closed under one name: every landed caller and every reloc_bindings witness of each address whose
  spelling it changes is in the unit), R-NFB4-3, R-NFB4-4, and the slot-19 item (5).
- **Header set (add-only):** engine/CSalVoice.h, engine/CSalBaseVoice.h, engine/CSalSwBaseVoice.h, engine/CSalSwBuffer.h, the CSalSw2D / 3D /
  CSalOpenAL / CSalOpenALVoice / CSalPlatform headers, and the Coda headers the closure needs. Not yours: stlport/*, libpk/* (request in
  HEADER_REQUESTS.tsv). A rename, a reorder of virtual declarations or a virtual-ness change goes to RULINGS_NEEDED.tsv first, unless it is an
  add-only opt-in whose default leaves every current includer byte-identical (ppid proof).
- **fold_list.tsv** is the coordinator's: propose lines in FOLD_LIST_ADDS.tsv with proof.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run; out-of-run witnesses go in HAND_TABLE_CHANGES.tsv.
  Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (stop at a gate that fails and hand back what you have)
1. **`slot36`** (small, first): R-NFB18-1 is ruled. 0x00C3F450 -> `?IsCreated@CSalBaseVoice@@UBE_NXZ`, 0x00C3F460 ->
   `?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z`, each with a descriptive line, basis `slot-position (SDK 2.10 fork; body differs)`.
2. **The bufdef + queue group as one unit** (NFB18's stage README): NFB4's 01_bufdef (regrade at `$W` first), step 02 definers, the 12 binder
   ports it lists, and 0x00C59880 SetPlayBuffer with its binder 0x00C5A2E0 if they fall in the same closure. Prove the cut closed under one
   name (every landed caller and every reloc_bindings witness of each respelt address inside it); sub-runs of about 15 rows that land in order
   are fine when each sub-run's own after-state stays one-name.
3. **Step 03** (statics + forced flips + ctors, R-NFB2-2) on the staged R-NFB4-1 opt-in; probe 0x00C3E4C0 first (R-NFB4-4). Then steps
   04-06, 0x00C5ACB0, the g_OpenAL family, slot 19, and the read-only regrade of B's 0x00C5B7C0 / 0x00C724F0.

Hand back each land-ready run as soon as it passes its gates, and keep `$A/stage/README.md` current (start it as a copy of NFB18's).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv; rows/, tests/, orig/, head/,
  HEADERS/ (mirroring rebuild/include, with logs/ppid.txt); EXPECTED_MOVES.tsv (each `from` as the tracker reads it at `$W`), T3_PULL.tsv,
  CATALOG_CHANGES.tsv, evidence/ (symeq of every gained deleting destructor), README.md (with the cut's closing proof).
- Root files: NOTES.md (count + landing order); FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv; runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line). List every
  reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), the stage state, rulings needed.
