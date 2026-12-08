# Agent NFB15 (2026-12-08): the Q59-2 port (B waits on it), then the do-while oracle probe

**Q59-2 is moot (coordinator, checked against the table 2026-12-08).**
- NFB1 gave 0x00B2EB20 its own spelling `??$find@K@...ABK@Z` (find<unsigned long>).
- The table now has `??$find@J@...ABJ@Z` only at 0x00616580 (B's line, witness 0x005FE840) and `find@K` only at 0x00B2EB20.
- Account B is waiting on this port (COORDINATION_LOG: "0x00616580: thanks; B waits for the Q59-2 port"). Naming that blocks B comes first
  (owner, 2026-12-08).

**Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (B's rows). None of the addresses below is.
- Never edit B's landed rows (the B-authored records `batches/*_landing_acctB_*`). B's 0x005FE840 already carries the right spelling: leave it.
- You change only A's landed rows, their selves, catalog labels and reloc_bindings lines. If a fix would need a B row, record it in
  RULINGS_NEEDED.tsv and move on.
- **Agent NFB14 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentNFB14`: do not touch either.
  - Its addresses are not yours: 0x00512CE0, 0x00517060, 0x0051AC70 and B's acctB_b12a17 suspects (0x0051C470 / 0x0051C920 / 0x0051D030 /
    0x00512CE0 / 0x00517060), 0x005CC530, 0x00615220, 0x012B8FF4.
  - Parked run rbt (`pending/2026-12-08_nfb13_held/runs/rbt`) owns 0x00AD3720 / 0x00AD6360 / 0x00AD6B50 / 0x00AD6FF0.
  - NFB14 holds the stlport headers: use the existing `FABLE_RETAIL_STLP_SET_FIND_TEMPLATE` (stlport/fable_map.h). Any new stlport opt-in goes
    in HEADER_REQUESTS.tsv.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentNFB15; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- `$W` (FABLE_ROOT) is at commit 12fa5d0cee. It is yours alone but strictly read-only:
  - never write, build or run any git command inside it (not even a read-only query);
  - export `PYTHONDONTWRITEBYTECODE=1`, and put every work directory under `$A`;
  - its manifest carries uncommitted lines for the unlanded tier-1b rows: leave them.
- The main checkout `/home/user/FableDecomp` is also read-only for you. This brief is newer than `$W`: read it there. If a row's source there
  differs from `$W`'s when you hand back, port from the main checkout's.
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. If it stays more than about 30 minutes with no
  land_check / run_template / cl process running, stop and hand back; never remove it yourself.
- **Disk:** about 2.5 GB free machine-wide, with two agents running. Keep `$A` small and delete object trees once a run is recorded.

## Read
1. `batches/2026-12-08_landing_def59_cb/` (README item 2, AGENT_NAME_FIXES.tsv), `pending/2026-12-08_nfb12_answers/B_ANSWERS.md` (0x00616580), and the
   NFB1 log entry ("NFB1 landed; two of your rows are free") in `docs/journal/2026-11/COORDINATION_LOG.md`.
2. In `pending/2026-12-06_alloc_factories/`:
   - `BRIEF_COMMON.md`, `BRIEF_DEF.md` and `BRIEF_DEF59.md` (respell / port method, gates, hand-back);
   - `BRIEF_NFB13.md`, `BRIEF_NFB14.md` and `README.md`.
3. Recent records with the same shape: `batches/2026-12-08_landing_nfb13_{cam2,rsz}`, `batches/2026-12-08_landing_nfb1_setfind` (if present).
4. The newest lines of `docs/pipeline/GOTCHAS.md`. These matter most:
   - symeq every gained `??_G` / `??_E`;
   - the lander compiles with the catalog's `CompilerFlags`;
   - re-run pk against HEAD's objects;
   - RN564-2 condition 4 is a substring test: keep the full symbol of an untouched pick-any copy out of TABLE_CHANGES reason text.
5. Tool kits: NFB13's `$S/w23/agentNFB13/tools/` (read only), `$S/w23/agentNFB10/tools/` (gates.sh), the shared gates in `$S/w23/tools/`.
   For item 2: `pending/2026-12-08_t1b14_held/binl/` (binlf2.py, trf.sh), T1B13's `$S/w23/agentT1B13/` binl kit and
   `pending/2026-12-08_t1b13_objmode/README.md`.

## Rules
- Everything in BRIEF_DEF59's "Rules you inherit":
  - byte purity;
  - add-only opt-ins in shared headers, with a ppid proof per header;
  - strict headers + strict leaf;
  - exact PDB spellings (a name from one PDB set is used as proven, and noted);
  - one address, one name everywhere: self, bindings, callers, catalog;
  - STL instances take the repo's STLport spelling (EXTRA_RULES 2026-11-20).
- **R-NFB11-3:** a binder-only port may land non-strict when strict stays exactly as at HEAD. Say so in the run README.
- **Header set (add-only):** the CTCCameraPointScriptedSpline header and the headers of any other A row your run ports. Not yours: stlport/*
  (NFB14), NScript / CQ_* / CV_* / CScript* / CWorld / CThing*, CCountedPointer.h, libpk/*. A rename or a change to virtual-ness in a shared
  header goes to RULINGS_NEEDED.tsv first.
- **TABLE_CHANGES.tsv:**
  - one line per (symbol, target), witnessed by a row of the run (a duplicate pair makes apply_table refuse the whole table);
  - a line witnessed outside the run goes in HAND_TABLE_CHANGES.tsv instead.
- Every T3_PORT_QUEUE line the run resolves goes, exact, in T3_PULL.tsv.
- **No git.** Write only under `$A`. Kill only PIDs you started. Never repeat a failing call more than twice with the same arguments.

## Scope, in order
1. **Run `q592`** (one run; hand it back as soon as it passes its gates):
   - 0x00616580's self: made-up `?find@CRetailTree_longkey@@QAE?AUiterator@1@ABJ@Z` (no `// Leaf` line) ->
     `??$find@J@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@V?$allocator@J@2@@std@@QBE?AU?$_Rb_tree_iterator@JU?$_Const_traits@J@std@@@1@ABJ@Z`.
     Port the row onto the STLport set<long> (FABLE_RETAIL_STLP_SET_FIND_TEMPLATE) and add its Leaf line.
   - 0x0075D8B0 CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing:
     - port it onto set<long> (Ego_r: ValidAnimList is a set<long> at +0xC0) so it binds find<long> by that self;
     - delete the slip line `?find@CAnimSet@@QAE?AUCAnimSetIterator@@ABJ@Z 00616580 0075d8b0`;
     - check the self's const-ness against both PDB sets (NFB12 read it as const) and respell it if they say so.
   - Census every other landed A row that binds or emits a stand-in spelling at 0x00616580; port it in the same run where small, else FLAGS.tsv.
   - Check every name against both PDB sets yourself.
2. **The do-while oracle probe** (evidence only, no landing). The landed rows 0x00D75060 (CQ_HangingTreeGoodScript::FinalRound) and 0x00EB8900
   (CV_MayorsInvitationScript::CMIInfoKeeper::Main) match by a `do { } while (0)` per-site lever on their terminate checks.
   - Write the plain form (no do-while) of each and run it through the binl c2 oracle (binlf2.py / trf.sh, T1B13 / T1B14 method).
   - If plain reaches EQ under a forced set, the do-while emulates compile order. Classify the row `compile_order` and draft a
     same-line-count `// Debt (compile-order ...)` relabel line for it. The coordinator decides; do not edit the row.
   - If no forced set reaches retail, the per-site note stands. Record the closest results.
   - Hand back `probe/` with CLASSIFY.tsv (address, class, forced set, result) and the drafts.

## Hand-back (run q592 in `$A/runs/q592/`, as BRIEF_DEF59)
- land_scripted form:
  - RESULTS.tsv, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, HAND_TABLE_CHANGES.tsv, relabel.tsv;
  - rows/, tests/, orig/ (from the main checkout when it is newer), head/, HEADERS/ (mirroring rebuild/include);
  - EXPECTED_MOVES.tsv (each `from` as the tracker reads it at `$W`), T3_PULL.tsv, evidence/ (symeq of every gained deleting destructor), README.md.
- Root files:
  - NOTES.md (with the count);
  - RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv, DEBT.tsv;
  - runs/EXPECTED_MOVES_ALL.tsv (`address old new run`, with a header line).
  - List every reloc_bindings line the run deletes or respells.
- Send a short SendMessage to "main" when q592 is ready and when the probe is done. End with a short report.
