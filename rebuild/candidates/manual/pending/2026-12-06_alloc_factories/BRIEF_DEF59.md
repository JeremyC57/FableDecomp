# Agent DEF59 (2026-12-08): the DEF naming lane after DEF58

You replace agent DEF58. Its runs ca and td landed (`batches/2026-12-08_landing_def58_ca`, `_td`):
- the CTCInventory ctor 0x00590D32, on engine/CTCInventory.h without the y-off pragma;
- its five STLport callees (0x005931DA / 0x00594DF4 / 0x00593ED0 / 0x00593A9D / 0x005932EA);
- `??_GCTCInventory` 0x00594CD2.

Its run cb is held (ruling Q58-1). Your worktree HEAD is the commit that added this brief.

**Owner (2026-12-08):** account A works this lane; account B (the other Claude account, branch `FullDecomp-B`) works the remaining
`UNMATCHED_ROWS.tsv` rows (now `reserved (acctB ...)`). **Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`**.
Your queue has none; 0x0082AFA0 below is B's, and you only answer its naming question. If a fix would need such an address, record it in
RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF59; W=$S/w23/wt_DEF59; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- **Read only:** DEF58's workspace `$S/w23/agentDEF58/` (NOTES.md, tools/, shim/, x/cb with t1.cpp / t2.cpp / e3.cpp).
- **Disk is tight.** About 4 GB are free for the whole machine; keep `$A` small and delete object trees once you no longer need them.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF56.md`, `BRIEF_DEF57.md`, `BRIEF_DEF58.md` (rules you inherit) and `README.md`
   ("R1 ruled"). `<YOU>` = `DEF59`.
2. **The DEF58 landing record** `rebuild/candidates/manual/batches/2026-12-08_landing_def58_ca/README.md`: rulings Q58-1, the held derived lines,
   and the AGENT_* files (NAME_FIXES, HELD, RULINGS_NEEDED, FLAGS, NOTES).
3. **B's question** `rebuild/candidates/manual/pending/2026-12-08_b_authoring/0082afa0/BLOCKED.md`.
4. **The tool kit:** `$S/w23/agentDEF58/tools/` and `shim/`, and `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/def56/`.
   Copy what you use into `$A/tools/`. The shared gates are in `$S/w23/tools/`.

## Rules you inherit
- Everything in BRIEF_DEF58's "Rules you inherit", plus Q58-1 and the gate practice in docs/HANDOFF.md ("Gate practice (2026-12-06)",
  R522-7).
- **Header set:** DEF58's (NUISystem_CClickable.h, CTCFishing.h, NUISystem_CComponent*.h, CTCInventoryItem.h, CTCInventory.h), plus
  `engine/CTCIdleScheduler.h`.
  - Changes are add-only.
  - A change to virtual-ness (e.g. dropping a user-declared `virtual ~CTCIdleScheduler()` for the implicit one) goes to RULINGS_NEEDED.tsv
    first, with the includer list.
  - The NScript, NCreatureMode, CAIStateGroup, CLevelScriptNoMasterBase and NCreatureMode_CModeHoverBase headers belong to the BEH lane:
    agent BEH68 runs at the same time.
- **EXPECTED_MOVES_ALL.tsv columns:** exactly `address old new run`, with a header line.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists.

## Scope, in order
Stop when your context runs low.
1. **`PRIORITY def59`** (NAME_FIXES_QUEUE.tsv), in this order:
   - **Run cb.** First, test the compiler-generated ~CTCIdleScheduler 0x004E3275, forced out of line and diffed against retail, as DEF58's
     untested next step says. If it matches, land the binder and the three tree selves 0x004DD56C / 0x004DD52B / 0x004DBC3A together. Then
     add the new row 0x004DFAC0, the ~map stub.
   - **The CTCInventory self flips**: 0x00582944 / 0x005907A6 / 0x00591E5E / 0x00591E8C onto engine/CTCInventory.h. Then hand back the 4
     derived slot lines held in the def58 records, now applicable.
   - **B's question (0x0082AFA0 BLOCKED.md):** which tree instance owns each of the byte-identical finds, 0x00616580 and 0x00B2EB20.
     - Work it out from the callers' Ego_r / FableWin types; test the hypothesis of a second tree keyed by long at +0x10.
     - Hand back a ruling with evidence, plus the NAME_FIXES for the 0x00616580 self and the binders.
     - Do not touch 0x0082AFA0.
   - **The rest of def58:** the iterator selves 0x004293DB..0x005CBF58, the distance selves 0x0042A8BD / 0x004753B1, D55-1, and the
     0x004DBBED note.
2. **The open DEF lines** of BRIEF_DEF58's scopes 2 and 3, in that brief's order.

## Gates and hand-back
As BRIEF_DEF58.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, RETAIL_DISCARDED.tsv (if any), runs/EXPECTED_MOVES_ALL.tsv, and the landing order.
- List every reloc_bindings line a run deletes or respells (the coordinator logs these for account B).
- End with a short report.
