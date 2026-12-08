# Agent DEF61 (2026-12-08): `PRIORITY def61`, the rest of def58 and the def60 leftovers on A's rows

Queue line `PRIORITY def61` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All of it is A's landed rows, their selves, their
catalog labels and their reloc_bindings lines.
- The Q59-2 part of the old def60 / def61 text is done (`batches/2026-12-08_landing_nfb15_q592`): leave 0x00616580 / 0x0075D8B0 / 0x00B2EB20.
- The def60 items once held for B (R60-1 bq409, R60-2 invpc) landed after B's yes (`batches/2026-12-08_landing_def60_{bq409,invpc}`). Not in scope.
- Account B's agents are stopped. If the owner restarts B and B's log asks for a naming change that blocks one of its rows, the coordinator may
  interrupt you for it.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows; 0x00590F0B is one).
- Never edit B's landed rows (`batches/*_landing_acctB_*`).
- If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF61; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit 9448171237. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. If a row's source there differs from `$W`'s when you hand back, port
  from the main checkout's.
- **Agent NFB16 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB16`: do not touch either. Its addresses are 0x004A9CB0, 0x004AC140,
  0x00C19250 and the PKCTRRedblackTree binders, and the 14 long-key finds of F-NFB15-2 (BRIEF_NFB16.md).
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 3 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. `batches/2026-12-08_landing_def60_inv/` (README "Left open", AGENT_FLAGS.tsv F60-4, AGENT_DEBT.tsv D60-5 / D60-6),
   `batches/2026-12-08_landing_def59_cb/AGENT_HELD.tsv` (rest of def58), `BRIEF_DEF58.md` scope 1 (the iterator / distance selves, D55-1).
2. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md`, `BRIEF_DEF60.md` and `README.md`.
3. Recent records with the same shape: `batches/2026-12-08_landing_def60_{inv,c298}`, `_nfb15_q592`.
4. The newest lines of `docs/pipeline/GOTCHAS.md`. These matter most:
   - symeq every gained `??_G` / `??_E`;
   - the lander compiles with the catalog's `CompilerFlags` (flag changes go in CATALOG_CHANGES.tsv);
   - re-run pk against HEAD's objects;
   - RN564-2 condition 4 is a substring test: keep the full symbol of an untouched pick-any copy out of TABLE_CHANGES reason text.
5. Tool kits: `$S/w23/agentNFB13/tools/` (read only), `$S/w23/agentNFB10/tools/` (gates.sh),
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`, the shared gates in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers + strict leaf;
  - exact PDB spellings (a name from one PDB set is used as proven, and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3:** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Header set (add-only):** engine/CTCInventory.h, engine/CInventoryDef.h, engine/NInventory_CTCInventoryBase.h, engine/CDefPointer.h, the
  navigator / enum headers your rows need, and the headers of any other A row your runs port.
  - Not yours: stlport/* (NFB16 holds it; request opt-ins in HEADER_REQUESTS.tsv), libpk/*, NScript / CQ_* / CV_* / CScript* / CWorld / CThing*,
    CCountedPointer.h, the CSalSw* / CSalOpenAL / Coda headers (nfb6).
  - A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs + callers), never edit it.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run; a line witnessed outside the run goes in
  HAND_TABLE_CHANGES.tsv.
- Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`fill`** (F60-4): the 11 landed rows whose self is the made-up `?fill_ENavigatorType@@...` (0x0085D6C0, 0x0098C120, 0x009D1C10, 0x00A5DB30,
   0x00A7D010, 0x00AE4FC0, 0x00B283B0, 0x00B955F0, 0x00BED0F0, 0x00C13A80, 0x00C13AA0).
   - Per address, identify the `std::fill` instantiation (iterator and value types) from the callers and both PDBs. Retail keeps identical fill
     bodies at their own addresses (def60_c298: 34 copies, none folded), so each gets its own spelling.
   - Respell each self and port its binders. Hold any address you cannot identify.
2. **`iter`** (rest of def58): the iterator selves 0x004293DB..0x005CBF58, the distance selves 0x0042A8BD / 0x004753B1, and D55-1, as BRIEF_DEF58
   scope 1 describes them.
3. **`invdef`** (D60-5): engine/CInventoryDef.h's FABLE_RETAIL_CINVENTORYDEF_FULL stub `enum EInventoryIdentifier { }` clashes (C2011) with the
   real enum in engine/NInventory_CTCInventoryBase.h. Make one definition win with an add-only opt-in that moves no current includer (ppid), so a
   TU can take both. If that is impossible add-only, write RULINGS_NEEDED.
4. **`oncreate`** (D60-6, only if context remains): 0x00582944 CTCInventory::OnCreate onto the shared headers. Its creature sub-def release is
   `dec [edi+4] ; jne` with no null test (0x005829BD), which no engine/CDefPointer.h release emits today: find the spelling that emits it, or hold
   with the closest result.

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
