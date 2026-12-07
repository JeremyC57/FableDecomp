# Agent BEH56 (2026-12-07): the behaviour lane after BEH55

You replace agent BEH55. Its uGP / uWR / uCZ landed (`batches/2026-12-07_landing_beh55_*`). Your worktree HEAD is the later landing commit.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH55.md` and `README.md` ("R1 ruled"). `<YOU>` = `BEH56`.
   - Workspace: `$S/w23/agentBEH56` (write only there).
   - Worktree: `$S/w23/wt_BEH56` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh55_uGP/README.md`**: rulings R55-1 to R55-4 and the open list. Also its
   AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv and R522_7.tsv.
3. **`$S/w23/agentBEH55/`** (NOTES.md, tools/, census/), read-only. Copy what you use. Shared coordinator tools are in `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH55: R41-1, R51-A, R52-1 and R50-4 / R53-4, and you run the post witness stage yourself.
- **Header set:** BEH55's, now including engine/CDiskFileWin32.h (GetPosition is declaration-only by default; body under
  `FABLE_RETAIL_CDISKFILEWIN32_GETPOSITION_BODY`, owner 0x0099ABD0 only) and engine/CCompressorZlib.h.
  - stlport/, fable_algorithm.h, engine/CTCInventoryStats.h and engine/CSpecialEffectsDef.h are the def lane's.
  - Before editing a header not named here, check it is not in BRIEF_DEF48.md's set, and say which in NOTES.
- **T3 lines:** land_check has no T3PORT switch.
  - Give the exact T3 line to retire (T3_PULL.tsv, no header line), or a re-key as old / new line files.
  - A line that only names your row in 0x form, and that you do not resolve, may be re-keyed (R55-1).
- **Claims:** a stale claim on your row is reported in RULINGS_NEEDED, never edited by you.
- **Processes:** never use pkill. Leave no background job running when you hand back.
- **Evidence files:** address + mnemonic only.
- **Landing marker:** **every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
  DEF48 runs at the same time.

## Scope, in order
Stop when your context runs low, and keep tool output short.
1. **R55-4 (ruled: adopt).** Split the landed descriptive `?g_staticInflate@@3USStaticInflateState@@A` (0x013D27EC) into the Ego_d statics
   `?InflateStream@CCompressorZlib@@0Uz_stream_s@@A` (0x013D27EC) and `?InflateInitialised@CCompressorZlib@@0_NA` (0x013D2824, from the
   +0x38 use).
   - Do it on CCompressorZlib.h, as private statics.
   - Respell every row that references the old symbol, and delete the descriptive line.
   - Show the data layout unchanged.
   - The same form applies to `?DebugMessage@@3P6IXPBD@ZA` (0x013BCA00) → `?m_harddiskErrorCallback@CAFile@@0P6IXPBD@ZA`, if the census allows
     (NAME_FIXES_QUEUE has 2 lines).
2. **0x00B2C8E0 and 0x0055D070.** These are the binders that emit `??_7CDiskFileWin32` from local models (T3 nf283, now keyed at 0x00B2C8E0).
   Port both onto CDiskFileWin32.h and retire the line.
3. **BEH54's remaining leads.**
   - The R522_7 leads 0x004AFB00 / 0x004C7CF0.
   - 0x005248B0's same-TU SetGamePersistentScript body (fold into the thing_manager.obj Option S unit, or declare the body only).
   - R54-3, only with an address-level second source.
4. **BEH50's eight vftable leads, each on its class's full slot model.**
5. **The rest.**
   - The 0x00859A20 FinishAction callers, found by relocation.
   - The older `PRIORITY beh56` lines.
   - The scope-4 leads.
   - The pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

## Gates for every new row
- Strict headers + strict leaf.
- The relocation-symbol check.
- pk_all vs HEAD: symeq every gained pick-any copy at a table address.
- vtgate2 (VTG_EXTRA = the run's SELF_SYMBOLS when it respells its own slot rows).
- hdrcheck2 `=same`, plus the includer proof (identical preprocessed output, or an object regrade for each changed includer; R55-3).
- A scan of every respelt symbol's retail callers.
- A link test for every stand-in kept.
- The post witness stage.

## Hand-back
- Runs in land_scripted format with EXPECTED_MOVES.tsv, plus:
  - EXPECTED_MOVES_ALL.tsv (with a header line);
  - NOTES.md;
  - RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv and HELD.tsv;
  - DEBT.tsv, if any;
  - the landing order.
- End with a short report.
