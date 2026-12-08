# Agent BEH70 (2026-12-08): `PRIORITY beh70`, the BEH naming lane after BEH69

Queue lines `PRIORITY beh70` in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`. All of it is A's landed rows, their selves, their
catalog labels and their reloc_bindings lines.
- **Already done, not in scope:** 0x00D72160's CHTG_Audience ctor respell (landed with T1B4 p0d72160) and 0x00D720E0 (landed, T1B4).
- Account B's agents are stopped. If the owner restarts B and B's log asks for a naming change that blocks one of its rows, the coordinator may
  interrupt you for it.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows).
- Never edit B's landed rows (`batches/*_landing_acctB_*`).
- If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentBEH70; W=<the worktree named in your launch prompt>; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. If a row's source there differs from `$W`'s when you hand back, port
  from the main checkout's.
- Another A agent may run at the same time in the other worktree; your launch prompt names it and its addresses. Do not touch its workspace.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 3 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH68.md`, `BRIEF_BEH69.md` (the rules you inherit,
   header set, gates, hand-back), `BRIEF_DEF59.md` (the land_scripted respell / port form) and `README.md`.
2. The BEH69 records `batches/2026-12-08_landing_beh69_{uBN,uBB,uCL}` (README, AGENT_NAME_FIXES.tsv, AGENT_DEBT.tsv, AGENT_HEADER_REQUESTS.tsv,
   RN69-*), `batches/2026-12-08_landing_t1b1_b1/AGENT_NAME_FIXES.tsv` (0x00893C00), and the BEH68 records `_beh68_{uTD,uCT,uMB,uHB}` (DEBT).
3. The newest lines of `docs/pipeline/GOTCHAS.md`. These matter most:
   - symeq every gained `??_G` / `??_E`;
   - the lander compiles with the catalog's `CompilerFlags`;
   - re-run pk against HEAD's objects;
   - RN564-2 condition 4 is a substring test: keep the full symbol of an untouched pick-any copy out of TABLE_CHANGES reason text;
   - an open claim line that names a 0x address holds that row at pre (the coordinator handles claims).
4. Tool kits: `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/beh66/`, `$S/w23/agentNFB13/tools/` (read only), `$S/w23/agentNFB10/tools/`
   (gates.sh), the shared gates in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_BEH69's "Rules you inherit" and BRIEF_DEF59's: byte purity; add-only opt-ins in shared headers with a ppid proof per
  header; strict headers + strict leaf; exact PDB spellings (one PDB set used as proven, noted); one address, one name everywhere; STL instances
  take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3:** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Header set:** BEH69's set (NCreatureMode*, CAIStateGroup* except CAIStateGroup_OpinionReactionRoot.h, CLevelScriptNoMasterBase,
  CThingSearchTools, NCreatureMode_CModeHoverBase.h, the new engine/CGlobal_ToggleTimeDisplayScript.h / CExpression_PickpocketScript.h), plus
  engine/CGameScriptInterface.h / CGameScriptInterfaceBase.h / fable_nscript_forward.h for the 0x00893C00 enum, add-only.
  - Not yours: stlport/*, libpk/* (NFB16), engine/CTCInventory*.h / CInventoryDef.h / the def headers (DEF61), the CSalSw* / CSalOpenAL / Coda
    headers (nfb6). Request those in HEADER_REQUESTS.tsv.
  - A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof, never edit it.
- **TABLE_CHANGES.tsv:** one line per (symbol, target), witnessed by a row of the run; a line witnessed outside the run goes in
  HAND_TABLE_CHANGES.tsv.
- Every T3_PORT_QUEUE line a run resolves goes, exact, in its T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`hair`** (0x00893C00): the row-local `enum EClothingCoversArea { CLOTHING_COVERS_HAIR = 0x10, CLOTHING_COVERS_FACIAL_HAIR = 0x80 }` ->
   the PDB enumerators COVERS_BODY_AREA_HEAD = 16 / COVERS_BODY_AREA_FACE = 128 (check both PDB sets for the full enumerator list).
   - engine/fable_nscript_forward.h has an empty `enum EClothingCoversArea { };` stand-in (line 115). If one shared definition can carry the PDB
     enumerators add-only (ppid: no includer moves), put it there and include it; else keep the row-local enum with the PDB names.
   - The three landed CV_BeardyBaldyScript rows (0x00E50150 / 0x00E50210 / 0x00E502E0) name the same enum: bring them along if they model it.
   - No byte change: prove each row's object is unchanged.
2. **`list`** (BEH69 NAME_FIXES):
   - 0x0094CB40's binder `??1?$CStlList@PAVCThing@@@@QAE@XZ` -> `??1?$_List_base@PAVCThingObject@@...@std@@QAE@XZ` at 0x00792240 (port the row
     off its local CStlList<CThing*> model; FableWin GetSeat uses list<CThingObject*>).
   - 0x0080FAD0's binder for 0x00668B60: find what it constructs, then respell or record why not.
   - The CHoverAnim pair 0x00743250 / 0x00743B10 (RN69-4, one source): find a second source before respelling; else HELD with what you tried.
3. **Rest of beh69** (line 14380), in its order: the two new headers and their includer moves plus the 0x00EED030 file rename; the 4 BEH68
   scaffolding emitters (only if a form without scaffolding exists; else record why not); the about 21 local CModeHoverBase models onto
   engine/NCreatureMode_CModeHoverBase.h; the 8 nB1 Allocs (0x00EE90A0 +7) onto CLevelScriptNoMasterBase; 0x00743DB0 (new row, batch form,
   with its manifest line); 0x008E3720 (optional).
4. **Only if context remains:** the older open `PRIORITY beh66` .. `beh60` lines, newest first.

## Hand-back (per run `$A/runs/<run>/`)
- Ports / respells in the land_scripted form (BRIEF_DEF59): RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv,
  relabel.tsv, rows/, tests/, orig/, head/, HEADERS/, EXPECTED_MOVES.tsv, T3_PULL.tsv, CATALOG_CHANGES.tsv, evidence/, README.md.
  New rows in the batch form (BRIEF_BEH69), with a screened DERIVED_TABLE_CHANGES_proposed.tsv.
- Root files: NOTES.md (with the count) and the landing order; FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv,
  R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv; runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  List every reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, header opt-ins (with macros), rulings needed.
