# Agent DEF57 (2026-12-08): the DEF naming lane after DEF56

You replace agent DEF56. Its ta / ib / ib2 / ic landed (`batches/2026-12-08_landing_def56_*`): 0x00593AC7's STLport tree destructor and the
20 made-up callers of 0x004292C0. tb (0x00589C55) is held (Q56-1). Your worktree HEAD is the commit that added this brief.

**Owner (2026-12-08):** account A resumes its lane; account B (the other Claude account, branch `FullDecomp-B`) works the remaining
`UNMATCHED_ROWS.tsv` rows. **Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (none of your queue is; if a
fix would need one, record it in RULINGS_NEEDED.tsv and move on).

## Environment
The scratchpad moved. The old path in BRIEF_COMMON (`/tmp/claude-0/-home-user-FableDecomp/5221bbec-.../scratchpad`) is now a symlink to it,
so either form works. Use:
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF57; W=$S/w23/wt_DEF57; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- Wine pipe trap: if no `wineserver` is running (`pgrep -x wineserver32`, read-only check), the first `wine` call boots services that inherit
  the caller's stdout and hang the grader. The coordinator keeps one booted; if it is gone, run `wine cmd /c exit </dev/null >/dev/null 2>&1`
  once before grading.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF56.md` (rules you inherit) and `README.md` ("R1 ruled"). `<YOU>` = `DEF57`.
   - Workspace: `$S/w23/agentDEF57` (write only there).
   - Worktree: `$S/w23/wt_DEF57` (FABLE_ROOT, read-only).
2. **The DEF56 landing records** `rebuild/candidates/manual/batches/2026-12-08_landing_def56_ta/README.md` (ruling Q56-1, the pass-1
   PassPattern trap, the "Open" list) and the `_ib`, `_ib2`, `_ic` records with their AGENT_NOTES.md, HELD, NAME_FIXES, FLAGS, DEBT files.
3. **The saved held run** `pending/2026-12-06_alloc_factories/held_def56_tb/`.
4. **The DEF lane's tool kit**, saved in the repo because the old scratchpad is gone:
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/` (gen/, shim/git, DEF56's AGENT_NOTES.md) and `agent_kits/earlier/`
   (ORIGIN.tsv; e.g. relocsym2.py and the DEF census scripts). Copy what you use into `$A/tools/` and fix any hard-coded scratchpad path.
   Shared gates: `$S/w23/tools/` (= `lane_tools/coordinator/*.py`).

## Rules you inherit
Everything in BRIEF_DEF56's "Rules you inherit" (the object-level gate for a binding, flag changes, condition 1 reachability, `??_EX` slots, one
exempt shape per flag set, symeq proof for unbound spellings, unpatched tools, exact T3_PULL lines, processes, evidence files, the landing
marker), plus Q56-1 and the gate practice in docs/HANDOFF.md ("Gate practice (2026-12-06)", R522-7).
- **PassPattern:** a row whose test prints a new `// Pass:` pattern says so in its README (land_check does not copy it into the catalog).
- **Header set:** DEF56's (NUISystem_CClickable.h, CTCFishing.h, the NUISystem_CComponent*.h headers; add-only). The NScript script,
  NCreatureMode, CAIStateGroup, CLevelScriptNoMasterBase, CGlobal_DebugCycleThroughSpeechScript and CThingSearchTools headers are the BEH
  lane's (BRIEF_BEH67.md). A rename or a change to virtual-ness inside a shared header goes to RULINGS_NEEDED.tsv first.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. BEH67 runs at the same time.

## Scope, in order
Stop when your context runs low.
1. **`PRIORITY def57`** (NAME_FIXES_QUEUE.tsv):
   - tb (0x00589C55, binder of 0x00593AC7): answer T3 nf334's 0x00589C55 line (the class port of its destructor family) so tb can land, or
     say exactly what blocks it;
   - the 0x00593ED0 / 0x00593EE9 / 0x004DD56C map unit (0x00593EE9 has no row: hand it back as a new row with its manifest line);
   - 0x005931F5 (list<NUISystem::CEditBox*> dtor) and 0x00440C40 (vector<CEnginePrimitiveHandle> dtor) with their binder 0x00589C55;
   - the made-up selves (0x004293DB .. 0x005CBF58) and the two distance selves 0x0042A8BD / 0x004753B1;
   - D55-1 if a form exists.
2. **The open DEF lines:** 0x0054DF50 (the third Q52-1 row); the CTCFishing.h port of 0x004804DE / 0x004830A1; the four Q50-1 opt-out
   re-ports (0x00682810 / 0x00603000 / 0x00680050 / 0x007CCF50); the 53 flattened sources.
3. **The rest:** F49-5 (the member-dtor selves first); the C-pragma probe; DEF51 / DEF50's scope-4 list and the `PRIORITY def51` lines.

## Gates and hand-back
As BRIEF_DEF56.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, RETAIL_DISCARDED.tsv (if any), runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- List every reloc_bindings line a run deletes or respells (the coordinator logs these for account B).
- End with a short report.
