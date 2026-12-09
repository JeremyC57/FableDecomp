# Agent DEF63 (2026-12-09): the rest of `PRIORITY beh71`, then `PRIORITY nfb21`

These are the queue lines `PRIORITY beh71` and `PRIORITY nfb21` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. The held folders are:
- `pending/2026-12-09_beh70_held/`;
- `pending/2026-12-09_def62_held/` (DEF62's resume notes);
- `pending/2026-12-09_nfb17_held/` (for nfb21).

All of it is A's landed rows, their selves, catalog labels and reloc_bindings lines.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows), and never edit B's landed rows
(`batches/*_landing_acctB_*`). If a fix needs a B row, write it in RULINGS_NEEDED.tsv and move on. Account B is stopped (owner: no relaunch).

**Owner questions stay open; do not work around them.** Leave these rows alone:
- RN61-1 (0x005334A0 / 0x00535AB0 / 0x00535AC0);
- H61-2 (0x004753B1 / 0x0047536C);
- RN69-4 (0x00743250 / 0x00743B10) and 0x00739E20;
- the two clothenum rows held on T3 nf328 (0x00DA6740 / 0x00E33B00).

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF63; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at bb6f7891e7, which has every landing so far. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you, and no git there either.
  - DEF62's read-only tracker simulation against main (`$S/w23/agentDEF62/tools/trkrunm.sh`, trkm.py, mkafterm.py, shimm/) may be reused.
- **Agent NFB20 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB20`: do not touch either.
  - Its addresses: the SalSw wave (CSalVoice / CSalSw* / CSalOpenAL* / Coda rows, `pending/2026-12-08_nfb2_salsw_wave/`), 0x00C5ACB0, the
    g_OpenAL family.
  - Also the libpk sound rows 0x00C13470 / 0x00C11D00 / 0x00C1C230 / 0x00C1BED0 and their headers (libpk/CSoundEventManager.h, CSoundEventSet.h,
    CFader.h, CAudioResources.h).
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.6 GB free machine-wide, with two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. The three held folders above. Also the records `batches/2026-12-09_landing_beh70_{scripts,scaff,list}` and
   `batches/2026-12-09_landing_def62_{bind668,insn,clothenum}` (insn's README covers its first, reverted attempt).
   - Work dirs, read only: `$S/w23/agentBEH70/` and `$S/w23/agentDEF62/` (tools, runs, NOTES). DEF62's NOTES names 0x00EEC390 as the cheapest
     first nB1 family.
2. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF59.md` (method, gates, hand-back), `BRIEF_DEF62.md`, `BRIEF_BEH70.md`,
   `BRIEF_NFB17.md` (for nfb21).
3. The newest lines of `docs/pipeline/GOTCHAS.md`. In particular:
   - a test's `// Pass:` string must equal its catalog PassPattern;
   - ONE add per (symbol, target), whatever the witness: the lander counts a second witness of the same pair, even one in the same file, as a
     duplicate;
   - run_template never installs HEADERS/;
   - an anonymous-namespace spelling stops at `?A0x`;
   - every gained pick-any copy must be EQ (R524-1) — check pk_all against the main bindings plus your tables before you hand back.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers and strict leaf;
  - exact PDB spellings (a one-PDB name is used as proven and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling.
- R-NFB11-3: a binder-only port may land non-strict when strict stays exactly as at HEAD.
- **Headers (add-only):** stlport/*, the NScript script-class headers (engine/CExpression_*, engine/CGlobal_*, engine/CLevelScript*), the
  CTCCreatureModeManager / CModeHoverBase headers, the CCrimeSet header, and the headers of any other A row your runs port.
  - libpk/* only outside NFB20's set.
  - A rename, a reorder of virtual declarations or a change in virtual-ness goes to RULINGS_NEEDED.tsv first, unless it is an add-only opt-in
    whose default leaves every current includer byte-identical (ppid proof).
- **TABLE_CHANGES.tsv:**
  - one line per (symbol, target), witnessed by a row of the run;
  - out-of-run witnesses go in HAND_TABLE_CHANGES.tsv;
  - every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **beh71 rest:**
   - `nb1`: the 8 nB1 script Alloc families (0x00EE90A0 +7), one class per run, in the run scripts + scaff form (BEH70's DEBT.tsv plan),
     cheapest first.
   - Then the ~21 row-local CModeHoverBase models, 0x00743DB0, the optional 0x008E3720, and the older beh66..beh60 lines, as far as the
     context allows.
2. **nfb21** (pending/2026-12-09_nfb17_held README):
   - D-NFB17-1: the 14 long-key find binders on local models (0x004CE4E0 0x0052DA20 0x0055FC90 0x005FB8F0 0x00698840 0x00698F50 0x006C58F0
     0x006E5660 0x00701940 0x0070A570 0x007F1B70 0x007F98E0 0x00802890 0x00801A50).
   - D-NFB17-2: the CCrimeSet members onto std::set<long> (0x00639590 0x00638D70 0x0065CE56 0x0065C2D0 0x0065A7A9 0x0065C146).
   - 0x00519F50's name, if its unit can be found.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- **land_scripted form:**
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv;
  - rows/, tests/, orig/, head/;
  - HEADERS/, mirroring rebuild/include, with logs/ppid.txt;
  - EXPECTED_MOVES.tsv, with each `from` as the tracker reads it at `$W`;
  - T3_PULL.tsv, CATALOG_CHANGES.tsv;
  - evidence/, with symeq of every gained deleting destructor;
  - README.md.
- **Root files:**
  - NOTES.md, with the count and the landing order;
  - FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  - List every reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report:
  - per run, the rows respelt or held;
  - the header opt-ins, with their macros;
  - any rulings needed.
