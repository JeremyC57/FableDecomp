# Agent DEF52 (2026-12-07): the naming lane after DEF51

You replace agent DEF51. Its fl / q1 landed (`batches/2026-12-07_landing_def51_*`). Your worktree HEAD is the later landing commit.
**Owner (2026-12-07): "one on naming, one on the 58".** This lane does naming; the BEH lane lands the tier-1 rows.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF51.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF52`.
   - Workspace: `$S/w23/agentDEF52` (write only there).
   - Worktree: `$S/w23/wt_DEF52` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def51_fl/README.md`**: rulings Q51-1 to Q51-4 and the open list. Also its AGENT_NOTES.md,
   HELD.tsv, NAME_FIXES.tsv, DEBT.tsv and FLAGS.tsv, and the q1 record's `coordinator/` evidence.
3. **`$S/w23/agentDEF51/`** (NOTES.md, gen/, held/eb, runs/q1/evidence for census51.py / trun.py / q1_delta.sh), read-only. Copy what you use.

## Rules you inherit
As BRIEF_DEF51: R41-1, R52-1 with the Option S reading, R42-2, the witness self-check (Q49-2), the one-PDB rule, and label normalisation in pk
compares.
- **Q50-2 as amended by Q51-4.** The evidence for condition 1 is two relocations in the same object:
  - the matched leaf relocates to `??_7X`;
  - that object's own `??_7X` slot relocates to the `??_GX` copy (same X).
  A copy whose vftable only a non-leaf helper references is not exempt.
- **Q51-1.** A census of a non-add-only header change swaps the header into a full include-tree copy, never an overlay. Your census also
  states how a landing can extend it: new includers, plus includers whose source or closure headers change later.
- **Q51-3 / R57-3.** A narrow respell that keeps HEAD's row-local model does not add a strict-header failure. Show HEAD raises the same
  warning.
- **Header set:** DEF51's, plus engine/CTCFishing.h (Q51-3, add-only). engine/CThingPlayerCreature.h is include-only (Q51-2).
  - The NScript script, NCreatureMode and CAIStateGroup headers are the BEH lane's (BRIEF_BEH61.md).
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
  - land_check has no `--release-t3`: give the exact T3_PULL line.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** gated call waits while `$S/LANDING_IN_PROGRESS` exists. BEH61 runs at the same time.

## Scope, in order
Stop when your context runs low.
1. **The EBOOL respell, 0x0047CEF3 (held/eb), under Q51-3.** Keep 0x004804DE / 0x004830A1's local CTCFishing and show HEAD's sources warn the
   same. Hand back the census that no landed object becomes newly NEQ.
2. **The Q50-2 preconditions, then the binding (last).**
   - Fix the 4 out-of-line copies (0x00535AB0, 0x00535AC0, 0x0054DF50, 0x00544D20) and 0x0047E196's 2 frame-pointer copies, or bring them back
     for their own ruling.
   - Then bind the four CActionParam `??_G` spellings, with RETAIL_DISCARDED.tsv in the Q51-4 form (object, symbol, the two relocations,
     symeq hash).
3. **0x005A3E47 / 0x005A79E6**, include-only (Q51-2), with DEF50's held/bp recipe.
4. **The `PRIORITY def52` queue lines:**
   - the four opt-out re-ports under the implicit dtor;
   - the CTCFishing.h port;
   - the 53 flattened sources.
5. **The rest:**
   - the C-pragma objects;
   - F49-5 (member-dtor selves first);
   - 0x004292C0 (STLport name in no PDB: a descriptive_names line);
   - DEF51 / DEF50's scope-4 list and the `PRIORITY def51` lines.

## Gates and hand-back
As BRIEF_DEF51.
- Hand back per run, with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  FLAGS.tsv, DEBT.tsv, RETAIL_DISCARDED.tsv (if any), runs/EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- End with a short report.
