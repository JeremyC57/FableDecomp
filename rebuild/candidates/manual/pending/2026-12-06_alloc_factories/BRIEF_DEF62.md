# Agent DEF62 (2026-12-09): the owner-free parts of `PRIORITY def62`, then `PRIORITY beh71`

Queue lines `PRIORITY def62` and `PRIORITY beh71` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`; held folders
`rebuild/candidates/manual/pending/2026-12-08_def61_held/` and `rebuild/candidates/manual/pending/2026-12-09_beh70_held/` (README, AGENT_*).
All of it is A's landed rows, their selves, catalog labels and reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). If a fix needs a B row, write it in RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).
**Owner questions stay open; do not work around them:** RN61-1 (0x005334A0 / 0x00535AB0 / 0x00535AC0 as one object) and H61-2
(0x004753B1 / 0x0047536C, a `__forceinline` stlport opt-in). Leave those rows alone.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF62; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit db067641c7, which has every landing so far. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you.
- **Agent NFB19 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB19`: do not touch either. Its addresses are the SalSw wave
  (CSalVoice / CSalSw* / CSalOpenAL* / Coda rows, `pending/2026-12-08_nfb2_salsw_wave/*CLOSURE.tsv`, 0x00C5ACB0, the g_OpenAL family).
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.9 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. Both held folders above, and the records `batches/2026-12-08_landing_def61_{fill,iterp}` and `batches/2026-12-09_landing_beh70_{scripts,scaff,list}`.
   Agent work dirs (read only): `$S/w23/agentDEF61/` and `$S/w23/agentBEH70/` (tools, runs, NOTES).
2. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF59.md` (method, gates, hand-back), `BRIEF_DEF61.md`, `BRIEF_BEH70.md`.
3. The newest lines of `docs/pipeline/GOTCHAS.md`, especially:
   - a test's `// Pass:` string must equal the row's catalog PassPattern (`rebuild/build_candidates.ps1`) or ship a CATALOG_CHANGES line;
   - grep every TABLE_CHANGES `add` (symbol, target) against reloc_bindings first (a duplicate pair fails the lander);
   - run_template never installs HEADERS/ (ship HEADERS/*.h with a ppid proof, logs outside HEADERS/);
   - a Leaf / RESULTS spelling in an anonymous namespace stops at `?A0x`;
   - symeq every gained `??_G` / `??_E`; Option S thin rows (one retail unit = one TU).

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity; add-only opt-ins in shared headers, ppid proof per header; strict headers +
  strict leaf; exact PDB spellings (a one-PDB name is used as proven and noted); one address, one name everywhere: self, bindings, callers,
  catalog; STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3:** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Header set (add-only):** stlport/*, libpk/*, the NScript script-class headers (engine/CExpression_*, engine/CGlobal_*, engine/CLevelScript*),
  the CTCCreatureModeManager / CModeHoverBase headers, and the headers of any other A row your runs port. Not yours: the CSal* / Coda headers (NFB19).
  A rename, a reorder of virtual declarations or a virtual-ness change goes to RULINGS_NEEDED.tsv first, unless it is an add-only opt-in whose
  default leaves every current includer byte-identical (ppid proof).
- **fold_list.tsv** is the coordinator's: propose lines in FOLD_LIST_ADDS.tsv with proof.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run; out-of-run witnesses go in HAND_TABLE_CHANGES.tsv.
  Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **def62 (owner-free part):**
   - `vec`: H61-1, 0x0085D6C0 (CThingMapCell) onto the shared STLport vector.
   - `insn`: 0x00C13A80 / 0x00C13AA0, the libpk `_Insert_n` selves: identify their element types (callers, both PDBs) and respell, or hold.
   - F61-3 (0x005B1AFD pragma) was already fixed by `batches/2026-12-08_landing_def61_iterp`: verify it, do not redo it.
2. **beh71** (pending/2026-12-09_beh70_held README), smallest first:
   - `bind668`: 0x00668B60's made-up binder `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z` in 0x0078E820 / 0x00793D20 / 0x0096C2E0 /
     0x0091EB60 -> `??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z` (both PDBs); then delete the table line
     and close T3 nf303 0x00668B60 (T3_PULL).
   - `clothenum`: the placeholder `EClothingCoversArea` in 0x00DA6240 / 0x00DA6740 / 0x00E7B970 / 0x00E33B00 onto
     FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM (no byte change expected).
   - `nb1`: the 8 nB1 script Alloc families (0x00EE90A0 +7), one class per run, in the run scripts + scaff form (BEH70's DEBT.tsv plan).
   - Then the CModeHoverBase rows, 0x00743DB0, 0x008E3720 and the older beh66..beh60 lines, as far as the context allows.
   - RN69-4 (0x00743250 / 0x00743B10) and 0x00739E20 wait on new evidence: leave them.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv; rows/, tests/, orig/, head/,
  HEADERS/ (mirroring rebuild/include, with logs/ppid.txt); EXPECTED_MOVES.tsv (each `from` as the tracker reads it at `$W`), T3_PULL.tsv,
  CATALOG_CHANGES.tsv, evidence/ (symeq of every gained deleting destructor), README.md.
- Root files: NOTES.md (count + landing order); FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
  DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv; runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line). List every
  reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
