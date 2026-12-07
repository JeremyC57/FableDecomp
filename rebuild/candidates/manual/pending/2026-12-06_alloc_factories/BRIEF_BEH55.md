# Agent BEH55 (2026-12-07): the behaviour lane after BEH54

You replace agent BEH54 (its uER / uMO landed, `batches/2026-12-07_landing_beh54_*`; uGP / uCZ held; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH54.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH55`). Workspace
   `$S/w23/agentBEH55` (write only there); worktree `$S/w23/wt_BEH55` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh54_uER/README.md`** (rulings R54-1 to R54-3, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / R522_7.tsv.
3. **`$S/w23/agentBEH54/`** (NOTES.md, held/uGP, held/uCZ), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH54 (R41-1, R51-A, R52-1, R50-4 / R53-4 included; run the post witness stage yourself). Header set: BEH54's plus engine/CMapInfo.h,
CRegion.h, CWorldMap.h, CDefinitionManager.h and the CDiskFileWin32 / CCompressorZlib headers. stlport/ and fable_algorithm.h are the def lane's.
Before editing a header not named here, check it is not in BRIEF_DEF47.md's set and say which in NOTES. land_check has no T3PORT switch: give
the exact T3 line to retire in T3_PULL.tsv (no header line); never hand back a run that passes only with a patched land_check. Never use pkill.
Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck,
pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF47 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **uGP (R54-2, ruled):** make `CDiskFileWin32::GetPosition` declaration-only by default in its header, with the body behind an opt-in that
   only the owner row 0x0099ABD0 defines (the retail way: callers call it out of line). This is not add-only, so regrade **every** landed
   includer of that header and show each identical to HEAD (R38-2 terms), and show the ~25 objects that defined the inline copy no longer emit
   it. Then land the respell onto `?GetPosition@CDiskFileWin32@@UBEJXZ`; with it, R54-1's slot-7 BAD should clear.
2. **uCZ:** the census of the ~30 landed sources that define a row-local CCompressorZlib / CCompressorZlib_Retail, then the Decompress port and
   respell at 0x00A3ABE0 and the 7 CACompressor / CCompressorZlib slot lines (landing beh53 DERIVED_skipped_bad_vftable.tsv), verified after the
   land in your sandbox; 0x00A3AB00's `_Retail` self.
3. BEH54's NAME_FIXES (0x0099AA90 CDiskFileWriter::Write made-up self); the two R522_7 leads 0x004AFB00 / 0x004C7CF0; R54-3 only if you find an
   address-level second source for the Ego_d CDefinitionManager static names.
4. BEH50's eight vftable leads; the 0x00859A20 FinishAction callers; the older `PRIORITY beh55` lines; the scope-4 leads; the pool
   (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained pick-any copy at a table address),
vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot rows); hdrcheck2 plus the includer proof (a full regrade for a
non-add-only header change); a scan of every respelt symbol's retail callers; a link test for every stand-in kept; the post witness stage. No
git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv,
HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, DEBT.tsv if any, EXPECTED_MOVES_ALL.tsv (net moves, header line) and the
landing order. End with a short report.
