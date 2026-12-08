# Agent NFB5 (2026-12-08): account B's new name lines (acctB_b12b7, 0x00C0B570's five spellings, 0x0129A168) and NFB3's follow-ups

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace". B's 0x006B97E0 (CFactionManager ctor) matches on its leaf and is held partly by one RELOC_NAME on A's wrongly named
0x006BAA70 (`pending/2026-12-08_b_authoring/006b97e0/HELD.md`), so run 1 is B-blocking. The rest are B's queued requests.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (0x006B97E0, 0x00C0B570, 0x00775350 and every other
`reserved (acctB ...)` row are B's). You change only A's landed rows, their selves, catalog labels and reloc_bindings lines. If a fix would
need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB5; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Shared worktree.** `$W` (FABLE_ROOT, at 2c631f2517) is also agent NFB4's. It is strictly read-only for both of you: never write, build or
  `git` inside it (not even read-only git queries); run Python with `-B`; every work directory under `$A`.
- The main checkout `/home/user/FableDecomp` (read-only for you) is newer: it has NFB3's landing (0x0059D9AD, 0x006B9D90 / 0x007713C0) and B's
  newest records. Before you port a row, compare its source in the main checkout with `$W`'s; if they differ, port from the main checkout's.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3 GB free machine-wide, three agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB3.md`, `README.md`.
2. The NFB3 record `batches/2026-12-08_landing_nfb3_trade/README.md` (+ AGENT_* files) and `_getdef`.
3. B's notes: `pending/2026-12-08_b_authoring/006b97e0/HELD.md` and `NAME_FIXES.tsv`, `.../00775350/NAME_FIXES.tsv`, `.../00c0b570/NOTES.md`; the
   `acctB_b12b7` lines of naming/NAME_FIXES_QUEUE.tsv; B's 2026-12-08 entries in `docs/journal/2026-11/COORDINATION_LOG.md`.
4. Tool kits: `$S/w23/agentNFB3/tools/`, `$S/w23/agentNFB1/tools/`, `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. The shared
   gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
  A name with no PDB source (libpk has none) takes a `DESCRIPTIVE_NAMES.tsv` line with its basis, in the spelling B's draft uses.
- **Header set (add-only):** the headers of the classes your runs respell (CCountedPointer / CFaction, the CRC headers, libpk/CFader.h and the
  libpk ramped-parameter headers). Not yours: `engine/CSalSw*.h`, `CSalBaseVoice.h`, `CSalOpenALVoice.h`, CCoda* (NFB4); NScript / CQ_* / CV_* /
  CScript* / CWorld / CThing* / CPlayerGui / OpinionReactionRoot (T1B3). Request those in HEADER_REQUESTS.tsv. A rename or a change to
  virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`dd6baa70`** (B-blocking): 0x006BAA70, landed as the made-up `?OnDie@@YIXPAVCTCMapwho@@@Z`
   (`rebuild/src/compiled/00/6b/CTCMapwho_OnDie_006baa70.cpp`), is `?DeleteData@?$CCountedPointer@VCFaction@@@@SIXPAX@Z` (Ego_r faction_manager.obj
   0x006F6610 + FableWin 0x024456B0). Port the row and every landed binder; respell self, bindings and catalog label. Say whether it is an ICF
   fold of other DeleteData instances (bytes + both PDBs) before choosing the self.
2. **`drift`**: 0x007720D0, landed as a made-up `MoveTowards` (`rebuild/src/compiled/00/77/global_MoveTowards_007720d0.cpp`), is `?Drift@@YIMMMM@Z`
   (FableWin 0x0261C950 + Ego_r 0x0077F0D0). Port the row and its landed binders. B's 0x00775350 inlines it at 2 of 5 sites: do not touch 0x00775350.
3. **`crc`**: 0x0129A168 is bound under two names (`g_CRCTable`, `CRC32TAB`). Decide the one name from the PDBs / headers and respell the
   minority side's landed users.
4. **`ramp`**: 0x00C0B570 (B's open row) is bound in landed rows under five spellings (`?SetTarget@CInterpolatedFloat_00c3a950@@QAEXMMM@Z`,
   `?Set@CSlot_00c0b380@@QAEXPAXJ0@Z`, `?SetTarget@CRampedParam@@QAEXPAXJ0@Z`, `@Sub_Construct@20`, `?Select@CGuiTree_00c38600@@QAEXPAX00@Z`). Respell the
   landed binders to B's descriptive spelling `?SetTarget@CRampedParam@@QAEXMMM@Z` (libpk/CFader.h FABLE_RETAIL_RAMPED_PARAM_SET_TARGET_PASS29)
   and hand back its descriptive line (basis: B's draft + libpk naming style). Check first that every one of the five really targets 0x00C0B570
   (a wrong witness is a delete, not a respell).
5. **Only if context remains:** `PRIORITY nfb5` (NAME_FIXES_QUEUE.tsv): H-NFB3-2 (0x007713C0 onto shared headers), H-NFB3-1 / D-NFB3-2, the name
   candidates 0x007719C0 / 0x0056D0C0 / 0x00771510. Not R-NFB3-3 (a header rename: ruling first) and not D-NFB3-3 (B decides R-NFB3-4).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/ (from the main checkout when it is
  newer), head/, HEADERS/ (if any), EXPECTED_MOVES.tsv, evidence/, README.md (which B row it frees).
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order. List every reloc_bindings line a
  run deletes or respells.
- End with a short report: per run, rows respelt / held, which B row it frees, header opt-ins (with macros), rulings needed.
