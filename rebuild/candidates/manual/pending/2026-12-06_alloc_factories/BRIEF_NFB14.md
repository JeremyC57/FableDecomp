# Agent NFB14 (2026-12-08): account B's acctB_b12a17 / acctB_b12b19 name requests

**Owner (2026-12-08, via B's log, verbatim):** "any naming changes that block your work are a priority to work on immediately with a new agent
in their own workspace".
- B landed `batches/2026-12-08_landing_acctB_b12a17` (0x00AE2E20) and `batches/2026-12-08_landing_acctB_b12b19` (five rows).
- B queued five name lines on A's rows in `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`: tag `acctB_b12a17` (line 14468) and tag
  `acctB_b12b19` (lines 14469-14472).
- Agent NFB13 runs at the same time in `$S/w23/wt_BEH69` / `$S/w23/agentNFB13` (NFB12 follow-ups): do not touch either.

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). None of the addresses below is.
- Never edit B's landed rows (the B-authored records `batches/*_landing_acctB_*`).
- You change only A's landed rows, their selves, catalog labels and reloc_bindings lines.
- If a fix would need a B row, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB14; W=$S/w23/wt_T1B2; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit 49539cb647, which has B's b12a17 / b12b19 landings and every A landing so far. It is yours alone but
  strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. This brief is newer than `$W`: read it there. If a row's source there
  differs from `$W`'s when you hand back, port from the main checkout's.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.6 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. B's records `batches/2026-12-08_landing_acctB_b12a17/` and `_acctB_b12b19/` (README, NOTES_*.md, NAME_FIXES_*.tsv, HEADERS_*.md), the
   five queue lines, and B's newest entry in `docs/journal/2026-11/COORDINATION_LOG.md` ("landings b12a17 (0x00AE2E20) and b12b19").
2. In `pending/2026-12-06_alloc_factories/`:
   - `BRIEF_COMMON.md`, `BRIEF_DEF.md` and `BRIEF_DEF59.md` (respell / port method, gates, hand-back);
   - `BRIEF_NFB13.md` and `README.md`.
3. Recent A records with the same shape: `batches/2026-12-08_landing_nfb13_{b12b17,cam2,b12b18,rsz}` (READMEs, AGENT_README.md).
4. The newest lines of `docs/pipeline/GOTCHAS.md`. These matter most:
   - Run `coordinator/symeq.py` on every gained `??_G` / `??_E` against a landed object. A pk `NOADDR` copy can become an NF532-4 NEQ once
     your run respells the address it sits at.
   - The lander compiles with the catalog's `CompilerFlags`, never the row's `// Flags:` line. Put any flag change in CATALOG_CHANGES.tsv.
   - Re-run pk against HEAD's objects as the lander does (nfb9b).
   - RN564-2 condition 4 is a substring test: keep the full symbol of an untouched pick-any copy out of TABLE_CHANGES reason text (nfb13_cam2).
5. Tool kits: NFB13's `$S/w23/agentNFB13/tools/` and `runs/*/` (read only), `$S/w23/agentNFB10/tools/` (gates.sh),
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`, and the shared gates in `$S/w23/tools/`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers + strict leaf;
  - exact PDB spellings (a name from one PDB set is used as proven, and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **Names with one non-PDB source** (owner 2026-11-25; CLAUDE.md): a GameCODA SDK name, or a style guess, takes a `descriptive_names.tsv`
  line with its basis (DESCRIPTIVE_NAMES.tsv in your hand-back). Never replace a proven name with one.
- **R-NFB11-3 (coordinator):** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Header set (add-only):** the stlport headers (fable_containers.h / fable_map.h / fable_set.h), the CStaticMapGenerationVisibiilityInfo
  header, the GUI tree-pane / list headers your rows need, and engine/CSalOutputKS.h.
  - B added FABLE_RETAIL_CSALFILE_CREATE in engine/CSalOutputKS.h and FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH in engine/CArray.h today:
    never rename or remove one.
  - Not yours, so request these in HEADER_REQUESTS.tsv: NScript / CQ_* / CV_* / CScript* / CWorld / CThing*, CCountedPointer.h, libpk/*,
    the camera-manager headers (agent NFB13).
  - A rename or a change to virtual-ness in a shared header goes to RULINGS_NEEDED.tsv first.
- **fold_list.tsv** is the coordinator's: propose a line in FOLD_LIST_ADDS.tsv with its proof (bytes + both PDBs + callers); never edit it.
- **TABLE_CHANGES.tsv:**
  - one line per (symbol, target), witnessed by a row of the run (a duplicate pair makes apply_table refuse the whole table);
  - a line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv instead.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **`mapdesc`** (acctB_b12a17, line 14468): 0x0051AC70's self becomes
   `??$__destroy_aux@PAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@@std@@YIXPAUCMapDesc@CStaticMapGenerationVisibiilityInfo@@0ABU__false_type@0@@Z`.
   - Check it against both PDB sets, including the retail spelling `Visibiility`.
   - Port the landed binders so they bind it. The landed 0x0051C470 binds the set<unsigned long> spelling at this address today.
   - The row 0x00507070 that relocates it is B's: do not edit it.
   - Then work through B's listed suspects (0x0051C470 / 0x0051C920 / 0x0051D030, 0x00512CE0, 0x00517060). For each, give the retail
     identity where evidence proves one, or record it in FLAGS.tsv.
   - B's 0x00AE2E20 RELOC_CONFLICT on the set<unsigned long> copy at 0x00AE76E0: say whether your run changes it.
2. **`round`** (acctB_b12b19, line 14469): 0x005CC530 `global_RoundToDecimalPlaces` -> `?GFRoundFloatNear@@YIMMJ@Z`.
   - FableWin only: one PDB, used as proven. Confirm the same-body claim.
   - Change the self, its catalog label and every landed binder.
3. **`lsize`** (acctB_b12b19, line 14470): 0x00615220 is an ICF-folded STLport list::size.
   - List every instantiation retail folds there: bytes, the instantiations each caller uses, both PDBs.
   - Pick the one name per the fold rule and give the self that name. Hand back the fold_list.tsv lines in FOLD_LIST_ADDS.tsv.
   - Today the manifest label is a CGuiControlTreePane stand-in.
4. **`guid`** (acctB_b12b19, line 14471): 0x012B8FF4. The landed row 0x00C5DB40 binds it as the descriptive `?g_anyDeviceGuid@@3U_GUID@@B`.
   - B's name is the GameCODA 2.10 SDK symbol `__GUID_00000000_0000_0000_0000_000000000000` (one source).
   - Decide which name the evidence favours (both are non-PDB). If the SDK one wins, respell the binding and hand back its descriptive_names
     line. One address, one name.
5. Line 14472 (0x00C5E220 dsEnumDevices) has no landed row. Do nothing except note it in NOTES.md for the row's future author.
6. **Only if context remains:** B's header-debt note, CLandscapeTesselatorBase.h `FABLE_RETAIL_LANDSCAPE_EDGE_STRIP_SIDE_ENUMERATORS` against
   CLandscapeBackgroundPatch.h's empty stand-in.
   - Propose how one definition wins (RULINGS_NEEDED.tsv).
   - Change nothing unless the change is add-only and no includer moves.

## Hand-back (per run `$A/runs/<run>/`, as BRIEF_DEF59)
- Each run uses the land_scripted form:
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv (out-of-run witnesses only), relabel.tsv;
  - rows/, tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include);
  - EXPECTED_MOVES.tsv, with each `from` value as the tracker reads it at `$W`; evidence/ (including symeq of every gained deleting
    destructor); README.md (which B request it serves).
  - A T3_PORT_QUEUE line the run resolves goes in its T3_PULL.tsv (exact line). Catalog flag / toolset changes go in CATALOG_CHANGES.tsv.
    descriptive_names.tsv adds / removes go in DESCRIPTIVE_NAMES.tsv / DESCRIPTIVE_REMOVES.tsv.
- Root files:
  - NOTES.md (with the count) and the landing order;
  - FOLD_LIST_ADDS.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  - List every reloc_bindings line a run deletes or respells.
- Send a short SendMessage to "main" for each run as it is ready.
- End with a short report: per run, rows respelt / held, which B request it serves, header opt-ins (with macros), rulings needed.
