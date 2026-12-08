# Agent NFB16 (2026-12-08): `PRIORITY nfb16`, the NFB13-15 follow-ups on A's rows (B is stopped)

Queue line `PRIORITY nfb16` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All of it is A's landed rows, their selves, their
catalog labels and their reloc_bindings lines.
- **Moved out of this unit (coordinator):** 0x00C5ACB0 (ScheduleSound / CalcParams, land1115gb) and H-NFB13-1 (the 27-row g_OpenAL family off
  CSalOpenAL) are Sal audio. They go with the SalSw wave (`PRIORITY nfb6`). Do not touch them.
- Account B's agents are stopped. If the owner restarts B and B's log asks for a naming change that blocks one of its rows, the coordinator may
  interrupt you for it.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows).
- Never edit B's landed rows (`batches/*_landing_acctB_*`). B's 0x00C2CBD0 already binds the virtual UAE destructor through libpk/CEventScript.h:
  leave it.
- If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB16; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit 9448171237, which has every landing so far. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. If a row's source there differs from `$W`'s when you hand back, port
  from the main checkout's.
- **Agent DEF61 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF61`: do not touch either. Its addresses are the def58 iterator /
  distance selves (0x004293DB..0x005CBF58, 0x0042A8BD, 0x004753B1), the 11 `?fill_ENavigatorType@@` rows and the CTCInventory / CInventoryDef rows.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 3 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. `pending/2026-12-08_nfb13_held/` (README, AGENT_HELD.tsv, AGENT_RULINGS_NEEDED.tsv R-NFB13-1, runs/pkself/README.md),
   `pending/2026-12-08_nfb14_held/AGENT_NAME_FIXES.tsv` (0x004A9CB0 / 0x004AC140), `pending/2026-12-08_nfb15_probe/AGENT_FLAGS.tsv` (F-NFB15-2).
2. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB14.md`, `BRIEF_NFB15.md` and `README.md`.
3. Recent records with the same shape: `batches/2026-12-08_landing_nfb14_mapdesc`, `_nfb15_q592`, `_nfb13_rbt`.
4. The newest lines of `docs/pipeline/GOTCHAS.md`. These matter most:
   - symeq every gained `??_G` / `??_E`;
   - the lander compiles with the catalog's `CompilerFlags`;
   - re-run pk against HEAD's objects;
   - RN564-2 condition 4 is a substring test: keep the full symbol of an untouched pick-any copy out of TABLE_CHANGES reason text;
   - an open claim line that names a 0x address holds that row at pre (the coordinator handles claims).
5. Tool kits: `$S/w23/agentNFB13/tools/` (read only), `$S/w23/agentNFB10/tools/` (gates.sh), the shared gates in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers + strict leaf;
  - exact PDB spellings (a name from one PDB set is used as proven, and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3:** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Shared headers, not local models (CLAUDE.md):** when a shared header exists, the row includes it. So the PKCTRRedblackTree family moves onto
  `libpk/PKCTRRedblackTree.h`; the local models do **not** become virtual (that is R-NFB13-1's answer).
- **Header set (add-only):** stlport/* (fable_containers.h / fable_map.h / fable_set.h; DEF61 requests from you), libpk/PKCTRRedblackTree.h and
  libpk/PKCTRList.h, and the headers of any other A row your runs port.
  - Not yours: NScript / CQ_* / CV_* / CScript* / CWorld / CThing*, CCountedPointer.h, libpk/CEventScript.h (B's includer), the CSalSw* / CSalOpenAL /
    Coda headers (nfb6), engine/CTCInventory.h / CInventoryDef.h (DEF61). Request those in HEADER_REQUESTS.tsv.
  - A rename, a reorder of virtual declarations, or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first, unless it is
    an add-only opt-in whose default spelling leaves every current includer byte-identical (ppid proof).
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof, never edit it.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run (a duplicate pair makes apply_table refuse the whole table).
  A line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv.
- Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`erase`** (small, first): 0x004A9CB0 and 0x004AC140's made-up selves -> the J `_Rb_tree` spellings the table already binds
   (`?_M_erase@?$_Rb_tree@JJ...AAEXPAU?$_Rb_tree_node@J@2@@Z` and `??1?$_Rb_tree@JJ...QAE@XZ`).
   - Check both against both PDB sets and against the STLport header's access / const-ness.
   - 0x004AC140 is also bound as `??1CCrimeSet@@QAE@XZ`. One address, one name: if retail folds a CCrimeSet dtor onto the tree dtor, prove the
     fold (bytes, both PDBs, callers) and propose it in FOLD_LIST_ADDS.tsv; else find which binding is wrong and respell it.
   - Port each landed binder of the made-up spellings onto the STLport set<long>.
2. **`pkctr`** (the R-NFB13-1 family). Gate it in this order; stop at the first gate that fails and hand back what you have:
   1. Read all of `libpk/PKCTRRedblackTree.h` and `libpk/PKCTRList.h` (the class is under `#if defined(FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23)`).
      Compare all 15 slots of retail vtable 0x012B2F0C (slot 14 = `??_G` 0x00C19660) with the slot order the header gives, through its base
      PKCContainer_00c17b70. Write the slot table to `$A/runs/pkctr/evidence/VTABLE.tsv`.
   2. If the orders differ, the fix must be an add-only opt-in whose default leaves every current includer (B's, through libpk/CEventScript.h)
      byte-identical: ppid plus a read-only regrade of those includers. If it cannot be add-only, write RULINGS_NEEDED and stop the run.
   3. Census the family before porting: every landed object that references a symbol bound to 0x00C19250 in any spelling (QAE, UAE and the made-up
      self `??1CListNode_00c19250@@QAE@XZ`). The held notes say "about 55"; a grep for the QAE spelling finds 14 source files. Hand back the census
      as `evidence/CENSUS.tsv` (address, spelling it binds, model it uses).
   4. Then port: the self 0x00C19250 -> `??1PKCTRRedblackTree@@UAE@XZ` on the libpk header (no PDB: the name rests on the file string
      `.\PKCTRRedblackTree.cpp` plus the header; descriptive_names line if it is not there yet), and the QAE binders onto the header.
      Split into sub-runs of a size the lander can grade (about 15 rows each) if the census is large.
3. **`longfind`** (F-NFB15-2): the 14 byte-identical long-key finds that still carry the made-up `?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z`
   (0x004D0980 0x0052DF20 0x00566F00 0x00566F50 0x00615870 0x0069CF90 0x006C7830 0x006E69E0 0x00701FC0 0x0070A860 0x007F1FA0 0x007F1FF0 0x007F9830
   0x008014F0).
   - Per address, identify the receiver type (set / map, key, value, comparator) from the callers and both PDBs. 14 addresses cannot share one
     instantiation unless retail folds them, and the table shows they are not folded.
   - Respell each self to its STLport instantiation and port its binders, as q592 did for 0x00616580. Hold any address you cannot identify (HELD.tsv).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form:
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv;
  - rows/, tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include);
  - EXPECTED_MOVES.tsv (each `from` as the tracker reads it at `$W`), T3_PULL.tsv, CATALOG_CHANGES.tsv, evidence/ (symeq of every gained
    deleting destructor), README.md.
- Root files:
  - NOTES.md (with the count) and the landing order;
  - FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  - List every reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
