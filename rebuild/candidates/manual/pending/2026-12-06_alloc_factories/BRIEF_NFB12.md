# Agent NFB12 (2026-12-08): account B's leftover requests and NFB11's open items (`PRIORITY nfb12`), then `PRIORITY def61` and `PRIORITY nfb9b`

You replace agent NFB11. Its six runs landed (`batches/2026-12-08_landing_nfb11_*`). Its held work, rulings and drafts are at
`pending/2026-12-08_nfb11_held` (README, AGENT_*.tsv, drafts/). Queue lines `PRIORITY nfb12`, `PRIORITY def61` and `PRIORITY nfb9b` are in
`rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All are A's landed rows, their selves and their bindings.

**If account B's log asks for a naming change that blocks one of its rows while you run, the coordinator may interrupt you for it.**

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). None of the addresses below is.
- Never edit B's landed rows (the B-authored records `batches/*_landing_acctB_*`).
- You change only A's landed rows, their selves, catalog labels and reloc_bindings lines.
- If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.
- Not yours: the Q59-2 line (0x00616580 / 0x0075D8B0 / 0x00B2EB20), which waits on the owner.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB12; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit f4e98e65d4, which has every NFB11 landing. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. This brief and `pending/2026-12-08_nfb11_held/` are newer than `$W`:
  read them there. If a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
- Agent T1B11 (tier 1b, script rows) runs at the same time in `$S/w23/wt_T1B2` / `$S/w23/agentT1B11`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 3 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. `pending/2026-12-08_nfb11_held/` (README, AGENT_HELD / DEBT / FLAGS / NAME_FIXES, drafts/).
2. In `pending/2026-12-06_alloc_factories/`:
   - `BRIEF_COMMON.md`, `BRIEF_DEF.md` and `BRIEF_DEF59.md` (respell / port method, gates, hand-back);
   - `BRIEF_NFB10.md`, `BRIEF_NFB11.md` and `README.md`.
3. NFB11's landing records `batches/2026-12-08_landing_nfb11_{shape,b12a12,b12b13,b12b13b}`: READMEs and AGENT_README.md.
   - B's requests: the `acctB_b12b11` / `acctB_b12b13` queue lines and B's records `batches/2026-12-08_landing_acctB_b12b11` / `_acctB_b12b13` (if present).
4. The newest lines of `docs/pipeline/GOTCHAS.md`:
   - a pk `NOADDR` copy can become an NF532-4 NEQ once the run's new vftable witnesses it. Run `coordinator/symeq.py` on every gained
     `??_G` / `??_E` against a landed object in `$S/wine/landverify`;
   - the claim-key note.
5. Tool kits:
   - NFB11's `$S/w23/agentNFB11/` (tools, x/mainhdr overlay; read only);
   - `$S/w23/agentNFB10/tools/` (gates.sh);
   - `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`;
   - the shared gates in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers + strict leaf;
  - exact PDB spellings (a name from one PDB set is used as proven, and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3 (coordinator):** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README;
  the header reconciliation is its own unit.
- **Header set (add-only):** engine/CTCShapeManager.h / NShape_*.h, the CAmbientCube header, engine/QuadricOptimiserTypes.h,
  engine/COptimisedPrimitive.h, engine/CSymbolMap.h, engine/CInventoryDef.h, engine/CTCInventory*.h, engine/NProgressDisplay.h,
  stlport/fable_containers.h / fable_map.h, the navigator / fill / CVectorMap headers your rows need, and the headers of any other A row your
  runs port.
  - B added opt-ins in several of these today: never rename or remove one.
  - Not yours, so request these in HEADER_REQUESTS.tsv: NScript / CQ_* / CV_* / CScript* / CWorld / CThing* (agent T1B11),
    CCountedPointer.h, libpk/*, engine/CCreatureAction_*.h / CCombatAction_*.h.
  - A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs); never edit it.
- **TABLE_CHANGES.tsv:**
  - one line per (symbol, target), witnessed by a row of the run (a duplicate pair makes apply_table refuse the whole table);
  - a line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv instead.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
0. **Account B's leftovers.** These come first, because naming that blocks B is a priority.
   - **`sort829`** (acctB_b12b13 line 3), one family unit:
     - 0x008298F0's self becomes STLport `sort<pair<long, CCountedPointer<CRegionConnectionNode>>*, CKeyPairCompareLess<...>>`;
     - its callees 0x008297F0 / 0x008296F0 (made-up SElement12 selves: the introsort loop and the final insertion sort) take their STLport
       spellings;
     - its binder 0x00829950 (now `?Sort@CVectorMap_T_12_00829950@`, which binds `?SetGuiBoolValue@@YIXPAXH_N@Z`) becomes
       CVectorMap<long, CCountedPointer<CRegionConnectionNode>, CKeyPairCompareLess<...>>::Update, per B.
     - Check every name against both PDB sets yourself.
   - **`vlong`** (acctB_b12b13 line 4): the 0x00454886 vector<long>::operator= binders.
     - 0x00517200 is a made-up `Copy_SNamedArray10_00517200` __copy over an unnamed {CCharString, vector<long>} element: identify the element
       and the function first.
     - 0x004EC174 is CObjectAugmentationsDef::operator=; it binds a local CLongVector model.
   - **0x00A25530:** only if its T3 lines (access1 / access2 / nf317 / nf321) resolve within your scope. Otherwise leave it; the draft is in
     the held folder.
1. **`shape2`** (acctB_b12b11 leftovers, D-NFB11-1):
   - 0x00762E10: its self becomes `?EditUpdateDisplacement@CTCShapeManager@@QAEXABVC3DVector@@@Z`, plus the port. NFB11's one attempt
     was 300 v 311 bytes; its notes on register use are in AGENT_HELD.tsv.
   - 0x00762AB0 InitialiseFrom.
   - The four D-NFB11-1 two-spelling targets.
   - F-NFB11-1: the EShape enumerators in 0x007624E0.
2. **`binders303`** (D-NFB11-2): port 0x006C0FD0 CTCBuyableHouse::Evict and 0x00892E30 CGameScriptInterface::SetThingHomeBuilding so they bind
   SetHomeBuilding / SetWorkBuilding (0x00512210 / 0x00512260). Then T3 nf303's two lines for those rows resolve: put them in T3_PULL.tsv.
   Also F-NFB11-4 (0x00C36340, two names) and F-NFB11-5 (0x00AD3720 binders), where small.
3. **`fillnav`** (`PRIORITY def61`, F60-4): the 11 landed rows whose self is the made-up `?fill_ENavigatorType@@...`.
   - Give each its retail identity from bytes, callers and both PDBs; STLport `fill` instances take the repo's spelling.
   - Prove the fold question both ways for each body (one name per address).
   - Split into several runs if the rows fall into independent groups.
4. **`def58it`** (`PRIORITY def61`): the iterator selves 0x004293DB..0x005CBF58 and the distance selves 0x0042A8BD / 0x004753B1
   (`batches/2026-12-08_landing_def59_cb/AGENT_HELD.tsv`).
5. **Only if context remains:** `PRIORITY nfb9b`.
   - The four QAE CSymbolMap dtor binders 0x006F9BE0 / 0x006FD330 / 0x006FD400 / 0x00AF2160 move onto engine/CSymbolMap.h.
   - Then delete `??1CSymbolMap@@QAE@XZ 006fd040`.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- Each run uses the land_scripted form:
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv (out-of-run witnesses only), relabel.tsv;
  - rows/, tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include);
  - EXPECTED_MOVES.tsv, with each `from` value as the tracker reads it at `$W`; evidence/ (including symeq of every gained deleting
    destructor); README.md (which B request it serves).
  - A T3_PORT_QUEUE line the run resolves goes in its T3_PULL.tsv (exact line). Catalog flag / toolset changes go in CATALOG_CHANGES.tsv.
    descriptive_names.tsv removes go in DESCRIPTIVE_REMOVES.tsv.
- Root files:
  - NOTES.md (with the count) and the landing order;
  - FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  - List every reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, which B request it serves, header opt-ins (with macros), rulings needed.
