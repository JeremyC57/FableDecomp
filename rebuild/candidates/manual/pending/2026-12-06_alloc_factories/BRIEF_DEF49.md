# Agent DEF49 (2026-12-07): the def lane after DEF48

You replace agent DEF48. Its runs sa / st landed (`batches/2026-12-07_landing_def48_*`). Your worktree HEAD is the later landing commit.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF48.md` and `README.md` ("R1 ruled"). `<YOU>` = `DEF49`.
   - Workspace: `$S/w23/agentDEF49` (write only there).
   - Worktree: `$S/w23/wt_DEF49` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def48_sa/README.md`**: rulings R48-1 to R48-3 and the open list. Also its
   AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv and FLAGS.tsv.
3. **`$S/w23/agentDEF48/`** (NOTES.md, gen/, held/sm_b, held/ap), read-only. Copy what you use. Shared coordinator tools are in `$S/w23/tools/`.
   - vtmi.py needs env `W` set to the root the object was built from.

## Rules you inherit
As BRIEF_DEF48: R41-1, R52-1 with R48-1's Option S reading, R42-2, the witness self-check, and the one-PDB rule.
- **Header set:** DEF48's (engine/CTCInventoryStats.h and engine/CSpecialEffectsDef.h included), plus the NUISystem CActionParam* headers
  for scope 2.
  - engine/CDiskFileWin32.h, CCompressorZlib.h, CAFile.h, CWorld.h and CThingManager.h stay with the BEH lane.
  - Before editing any other header, check it is not in BRIEF_BEH56.md's set, and say which in NOTES.
- **T3 lines:** give the exact T3 line to retire (T3_PULL.tsv, no header line), or a re-key as old / new line files.
- **Unpatched tools:** never hand back a run that passes only with a patched land_check or gate tool.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
  BEH56 runs at the same time.
- **Derived lines:** `??_E` slot lines are not landed (coordinator practice). Do not hand them back as HAND lines.

## Scope, in order
Stop when your context runs low, and keep tool output short.
1. **R48-2 (ruled: not debt yet).** Retail's `??_GCSpecialEffectsDef` at 0x00454647 is /Os with the implicit ~CSpecialEffectsDef expanded inline.
   - Owner R1: "do them the way retail does if possible". Try further plain-C++ forms that change VC7.1's inlining decision, and record each:
     - member and base declaration order as the PDB layout gives it;
     - which members have non-trivial dtors;
     - a header-declared vs implicit dtor;
     - `#pragma inline_depth` / `auto_inline` scopes.
   - No `__forceinline` unless ASM_RULES allows it.
   - If a form reproduces 0x00454647, port 0x00454629 / 0x00454647 / 0x0045C8C3 (slot 18 respell). That retires the last map() binder and
     T3 nf303.
   - If none does, hand back the written model of the difference and hold.
2. **R48-3 (ruled: no new NEQ).** Binding the four CActionParam `??_G` PDB spellings may not make the 113 copies in 69 landed objects newly NEQ.
   - Census the 69 objects first.
   - Port the emitters onto the shared CActionParam headers, in batches that keep every copy EQ. DEF48's drafted inline-dtor opt-ins are in
     held/ap.
   - Bind the spellings only once no landed object would become newly NEQ.
3. **The rest.**
   - 0x0045C91D's made-up self (the PDB `GFSerialiseMapBinaryOut` is already bound there; F48-3).
   - 0x005BF77D (nf303 line 851).
   - The full port of 0x00AD94F0.
   - DEF45's open NAME_FIXES.
   - The CTCInventoryStats FrameUpdate / ConstructScreen ports.
   - F42-1 / F42-2.
   - nf308.
   - Campaign runs 4-5.
   - 0x0062A180 + the CWorld rows.
   - 0x0057A28B.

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
- Hand back per run, with:
  - NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv;
  - FLAGS.tsv, if any;
  - runs/EXPECTED_MOVES_ALL.tsv (with a header line);
  - the landing order.
- End with a short report.
