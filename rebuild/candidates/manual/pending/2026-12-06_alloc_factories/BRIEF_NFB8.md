# Agent NFB8 (2026-12-08): account B's newest name requests on A's landed rows (acctB_b12a7, acctB_b12b8, acctB_b12b9)

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace". B queued three fixes on A's landed rows in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` (lines tagged
`acctB_b12a7`, `acctB_b12b8`, `acctB_b12b9`) and in its 2026-12-08 entries of `docs/journal/2026-11/COORDINATION_LOG.md`. They feed B's matched
0x0048E0A2 (held READY for an owner ruling) and B's open 0x00645853, and 0x006BB2F0 now has two names (B's binding from 0x00500540 says
`?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z`, A's self says a CXMVPlaybackInfo ctor).

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (0x0048E0A2 and 0x00645853 are B's; their catalog labels
and selves are B's to set when they land). You change only A's landed rows, their selves, catalog labels and reloc_bindings lines. If a fix
would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB8; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT, at the commit that added this brief) is yours alone but strictly read-only: never write, build or run any git command
  inside it (not even read-only queries); export `PYTHONDONTWRITEBYTECODE=1`; every work directory under `$A`. The main checkout
  `/home/user/FableDecomp` is read-only for you; if a row's source there differs from `$W`'s when you hand back, port from the main checkout's.
- Agent NFB7 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentNFB7`: do not touch either.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Disk:** about 3 GB free machine-wide, two agents running. Keep `$A` small; delete object trees once a run is recorded.

## Read
1. In `pending/2026-12-06_alloc_factories/`: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF59.md` (respell / port method, gates, hand-back),
   `BRIEF_NFB3.md`, `BRIEF_NFB5.md`, `README.md`.
2. B's notes: `pending/2026-12-08_b_authoring/0048e0a2/` (READY.md, NAME_FIXES.tsv), `pending/2026-12-08_b_authoring/00645853/` (NOTES.md,
   NAME_FIXES.tsv), `batches/2026-12-08_landing_acctB_b12a7/` (README, NAME_FIXES_00500540.tsv).
3. A recent respell-by-port record: `batches/2026-12-08_landing_nfb5_{dd6baa70,drift}` (+ AGENT_*).
4. Tool kits: `$S/w23/agentNFB5/tools/`, `$S/w23/agentNFB3/tools/`, `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`. The shared
   gates are in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit": byte purity, add-only opt-ins in shared headers (ppid proof per header), strict headers +
  strict leaf, exact PDB spellings (one PDB set used as proven, noted). One address, one name everywhere (self, bindings, callers, catalog).
- **Header set (add-only):** engine/CGameTimeManager.h, engine/CSubtitleRenderer.h, engine/NPlayerGui_CStatBar.h,
  engine/NPlayerGui_CDrawQuestInfo.h, the CTCBetting header and the headers of any other A row your runs port. Not yours: NScript / CQ_* / CV_* /
  CScript* / CWorld / CThing* (tier-1b), CCountedPointer / libpk / CDefinitionManager / CGameDefinitionManager (NFB7). Request those in
  HEADER_REQUESTS.tsv. Never rename or remove an existing opt-in macro (B's drafts use them). A rename or a change to virtual-ness in a shared
  header goes to RULINGS_NEEDED.tsv first.
- If you add the protected static `__fastcall` DrawStatBox overload to engine/NPlayerGui_CStatBar.h, name its macro in your report: B's
  0x00645853 needs the same declaration (its NOTES.md), so one opt-in serves both.
- **TABLE_CHANGES.tsv:** one line per (symbol, target); a duplicate pair makes apply_table refuse the whole table.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. **No git.** Write only under `$A`. Kill only PIDs you
  started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`villagetime`** (acctB_b12a7): 0x006BB2F0, landed as `CXMVPlaybackInfo::CXMVPlaybackInfo` over a local `C006bb2f0` model
   (`rebuild/src/compiled/00/6b/CXMVPlaybackInfo_CXMVPlaybackInfo_006bb2f0.cpp`), is `?SetAsUsingVillageTime@CGameTimeManager@@QAEX_N@Z`
   (Ego_r game_time_manager.obj order + FableWin LoadRegion call). Port the row onto engine/CGameTimeManager.h, respell its self and catalog
   label, and fix every other landed binder of the old spelling (census). Confirm the body against the PDB member (the 7-byte store).
2. **`drawbox`** (acctB_b12b8): A's landed 0x00643EB2 (`NPlayerGuiCDrawQuestInfo_DrawBox_00643eb2.cpp`, lines 43-44) calls 0x0048E0A2 as a
   made-up free `?DrawBox@@YIX...PAUCRetailHandleVector@@...`. Port it so its object emits B's PDB spelling
   `?DrawBox@CSubtitleRenderer@@SIXABVCEnginePrimitivePrepareInfo@@AAV?$vector@VCEnginePrimitiveHandle@@...@std@@ABVC2DBoxF@@W4EEngine2DLayer@@@Z`
   (FableWin 0x01A652F6 + Ego_r 0x0049713F; already bound from B's 0x0048FAA0), and delete the old binding line.
3. **`statbar`** (acctB_b12b9): 0x00645853 (B's) is `?DrawStatBox@CStatBar@NPlayerGui@@KIX...` (protected static __fastcall, Ego_r + FableWin).
   A's landed callers bind it as public `SIX`: 0x00645CE9 (`CStatBar_DrawStatBox_00645ce9.cpp`, re-declares a local CStatBar over
   CRetailVector) and 0x00646A46 (`NPlayerGuiCStatBar_DrawStatBoxWithText_00646a46.cpp`). 0x00646A46 itself is landed as the free
   `?DrawStatBoxWithText@@YIX...` but is `?DrawStatBoxWithText@CStatBar@NPlayerGui@@SIX...` (FableWin 0x02100BC5); its caller 0x007E5680
   (`CTCBetting_DrawPreparePrimitivesForRendering_007e5680.cpp`) binds the free spelling. Port the three rows onto engine/NPlayerGui_CStatBar.h
   (no local CStatBar), respell the 0x00646A46 self and catalog label, and leave one spelling per address.
4. **Only if context remains:** `PRIORITY nfb5` leftovers that NFB7 does not take (ask nothing; list them in NOTES.md instead).

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- land_scripted form: RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, relabel.tsv, rows/, tests/, orig/ (from the main checkout when it is
  newer), head/, HEADERS/ (if any), EXPECTED_MOVES.tsv, evidence/, README.md (which B row it serves).
- Root files: NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, header line), the landing order. List every reloc_bindings line a
  run deletes or respells.
- End with a short report: per run, rows respelt / held, which B row it serves, header opt-ins (with macros), rulings needed.
