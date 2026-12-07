# Agent DEF53 (2026-12-07): the naming lane after DEF52

You replace agent DEF52. Its eb / oc / bp / od landed (`batches/2026-12-07_landing_def52_*`). Your worktree HEAD is the later landing commit.
**Owner (2026-12-07): "one on naming, one on the 58".** This lane does naming; the BEH lane lands the tier-1 rows.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF52.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF53`.
   - Workspace: `$S/w23/agentDEF53` (write only there).
   - Worktree: `$S/w23/wt_DEF53` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def52_eb/README.md`**: rulings Q52-1 to Q52-4 (and F52-6), and the open list. Also its
   AGENT_NOTES.md, HELD.tsv, `held_bind/BLOCKERS.txt`, NAME_FIXES.tsv and FLAGS.tsv, and `..._od/coordinator/SYMEQ_AND_PARITY.txt`.
3. **`$S/w23/agentDEF52/`** (NOTES.md, gen/ with q2class.py and census2.py, held/bind, held/od_t3), read-only. Copy what you use.

## Rules you inherit
As BRIEF_DEF52, with Q50-2 now amended by Q52-2 / Q52-3 / F52-6 (this landing's README, rulings 1 to 3):
- **Condition 1 is reachability** from a retail-verified root inside the copy's own object (the matched leaf, or a function pk reports EQ at
  its bound address). Each intermediate `??_GY` is EQ at its bound address or already on RETAIL_DISCARDED.tsv. Record the whole chain per copy.
- **`??_EX` slots:** read the weak-external record and confirm its default is that object's `??_GX`.
- **One exempt shape per (symbol, proven flag set):** a non-default flag set needs another copy in the object that is EQ only under those
  flags, plus a shared-header TU that reproduces the shape under symeq.
- **Proof for unbound spellings:** pk reports them NOADDR, so prove copies by symeq, relocations included.
- **Header set:** DEF52's (CTCFishing.h included, add-only). engine/CThingPlayerCreature.h is include-only.
  - The NScript script, NCreatureMode and CAIStateGroup headers are the BEH lane's (BRIEF_BEH62.md).
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
  - land_check has no `--release-t3`: give the exact T3_PULL line.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. BEH62 runs at the same time.

## Scope, in order
Stop when your context runs low.
1. **The Q50-2 binding preconditions:**
   - 0x004804DE / 0x004830A1 / 0x0058AF10: their out-of-line `??_G` copies (od's recipe);
   - bind `??_GCActionParamString`;
   - 0x0047E196 under Q52-3;
   - 0x0056AD40 with `RELEASEDATA_DECL_ONLY` (T3 nf383 is retired by it), and 0x0058578B with nf391 pulled and restored if pk-identical
     (Q52-4).
2. **The Q50-2 binding:** derived classes first, the base last, under the reachability rule. Widen the census to every tree (F52-8). Write
   RETAIL_DISCARDED.tsv with object, symbol, the reachability chain and the symeq hash.
3. **The `PRIORITY def53` / `def52` queue lines:**
   - the NUISystem_CComponent.h port of oc's three rows;
   - 0x00592BCE;
   - the CTCFishing.h port;
   - the four Q50-1 opt-out re-ports;
   - the 53 flattened sources.
4. **The rest:**
   - F49-5;
   - 0x004292C0 (descriptive_names line);
   - the C-pragma probe;
   - DEF51 / DEF50's scope-4 list.

## Gates and hand-back
As BRIEF_DEF52.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, RETAIL_DISCARDED.tsv (if any), runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
