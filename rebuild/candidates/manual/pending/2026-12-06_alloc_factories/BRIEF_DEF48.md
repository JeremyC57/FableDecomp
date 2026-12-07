# Agent DEF48 (2026-12-07): the def lane after DEF47

You replace agent DEF47. Its runs ab / mc / mp / ct / rl / tr landed (`batches/2026-12-07_landing_def47_*`). Your worktree HEAD is the later
landing commit.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF47.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF48`.
   - Workspace: `$S/w23/agentDEF48` (write only there).
   - Worktree: `$S/w23/wt_DEF48` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def47_ab/README.md`**: rulings R47-1 to R47-4, the derived-line decisions and the open
   list. Also its AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv, FLAGS.tsv and DERIVED_skipped.tsv.
3. **`$S/w23/agentDEF47/`** (NOTES.md, gen/, held/), read-only. Copy what you use. Shared coordinator tools are in `$S/w23/tools/`.
   - For vtmi.py, set `W` to the root the object was built from.

## Rules you inherit
As BRIEF_DEF47: R41-1 as applied at def41 / def45, the R52-1 link rule, R42-2, and the witness self-check (landing beh53 ruling 5).
- **Header set:** DEF47's, plus engine/CTCInventoryStats.h and engine/CSpecialEffectsDef.h.
  - CWorld.h, CThingManager.h, CDiskFileWin32.h and CCompressorZlib.h stay with the BEH lane.
  - Before editing any other header, check it is not in BRIEF_BEH55.md's set, and say which in NOTES.
- **T3 lines:** land_check has no T3PORT / release switch.
  - Give the exact T3 line to retire (T3_PULL.tsv, no header line), or a re-key as old / new line files.
  - A line that only names your row and that you do not resolve can be pulled for the land and restored unchanged (R47-2). Say so in
    RULINGS_NEEDED.
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
  BEH55 runs at the same time.
- **Naming:** a name in one PDB name set is used as proven, with no descriptive_names line (R47-1). Any other name not in a PDB set needs a
  DESCRIPTIVE_NAMES line with its basis.

## Scope, in order
Stop when your context runs low, and keep tool output short.
1. **The three map() binders (R47-3 / R47-4).**
   - 0x00454629, 0x00453888 and 0x0045C8D3 bind made-up or misplaced spellings to 0x004533C5.
   - Respell 0x00453888's self `??0CStringOwner_00453888@@` → `??0CSpecialEffectsStringMap@@QAE@XZ` (FableWin 0x019354B8). Then port the binders
     onto engine/CSpecialEffectsDef.h.
   - That ends 0x004533C5's split_pdb_multi, and retires T3 nf303 (now keyed at 0x00454629).
2. **nf334 at 0x005D88FA.** The CTCInventoryStats `??_G` made-up self `CTCInventoryStats_ScalarDeletingDestructor`.
   - The ctor and dtor objects already emit `??_G` with bytes EQ.
   - Pull the line with it, then verify the derived `??_E` slot line in your sandbox and hand it back.
3. **The CActionParam family `??_G` lines** at 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD.
   - They are bound to `??_GCActionParam@@UAEPAXI@Z`, with no NUISystem scope.
   - Find the PDB spellings, respell, and then the four derived `??_E` NUISystem slot lines.
4. **The rest.**
   - 0x005BF77D (nf303 line 851; DEF46's PDB_EVIDENCE.txt).
   - The full port of 0x00AD94F0.
   - DEF45's open NAME_FIXES.
   - The CTCInventoryStats FrameUpdate / ConstructScreen full ports.
   - F42-1 / F42-2.
   - nf308.
   - Campaign runs 4-5.
   - 0x0062A180 + the CWorld rows.
   - 0x0057A28B.
   - `??4CTavernTableDef@@` at 0x00485125 / 0x004853BD, only with proof of their class from the callers.

## Gates for every new row
- Strict headers + strict leaf.
- The relocation-symbol check and ppcheck.
- pk_all vs HEAD.
- vtgate2 on every `??_7` (stock vtmi.py for MI).
- hdrcheck2 `=same`, plus a preprocess compare of each changed header's landed includers.
- The R41-1 census.
- A link test for every stand-in kept.
- The post witness stage.

## Process and hand-back
- No git. Write only under `$A`. Kill only your own PIDs.
- Hand back per run and per batch, with:
  - NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv;
  - FLAGS.tsv, if any;
  - runs/EXPECTED_MOVES_ALL.tsv (net moves, with a header line);
  - the landing order.
- End with a short report.
