# Agent DEF47 (2026-12-07): the def lane after DEF46

You replace agent DEF46 (its cv / cw / sd landed, `batches/2026-12-07_landing_def46_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF46.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF47`). Workspace
   `$S/w23/agentDEF47` (write only there); worktree `$S/w23/wt_DEF47` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def46_cv/README.md`** (R46-1, R46-2, R45-2, R45-4, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / FLAGS.tsv; the DEF45 record `2026-12-07_landing_def45_sv/README.md`.
3. **`$S/w23/agentDEF46/`** (NOTES.md, gen/, held/005f9bb2/, held/005bf77d/), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF46 (R41-1 as applied at def41 / def45; R52-1 link rule; R42-2). Header set: DEF46's (stlport/fable_map.h included). CWorld.h and
CThingManager.h stay with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH54.md's set and say which in NOTES.
land_check has no T3PORT / release switch: give the exact T3 line to retire (T3_PULL.tsv, no header line) or a re-key as old / new line files;
never hand back a run that passes only with a patched land_check or gate tool. Before handing back, run the witness stage of land_check post
yourself; a table line of your rows that is no longer reproduced is fixed or deleted in TABLE_CHANGES (landing beh53 ruling 5). Never use pkill.
Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck,
pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. BEH54 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **R46-2 (ruled):** respell 0x005F9BB2 to `??4?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEAAV0@ABV0@@Z`
   (template structure; in no PDB name set, so add a DESCRIPTIVE_NAMES line with its basis: Ego_r's AbilityButtons member type plus the
   implicit operator=); delete the made-up `??4CAbilityButtonMap@@` binder; then port 0x005F3DC6 CTCInventoryAbilities::Copy, which retires the
   last stale `?Copy@CTCInventoryBase@@` line at 0x005BFB96. Leave `??4CTavernTableDef@@`'s other addresses (0x00485125 / 0x004853BD) alone
   unless you prove their names.
2. **The ctor 0x005CD2A6 (R45-4):** `map<unsigned long,long>::map()` at the placeholder 0x004533C5 first (its four made-up binders), then the
   ctor, which ends 0x01254ADC's split.
3. **nf334 (now keyed at 0x005D88FA):** the CTCInventoryStats `??_G` made-up self; pull the line with it. The made-up selves of the owner rows
   0x004507A1 / 0x00451046 (DEF46 NAME_FIXES).
4. 0x005BF77D (nf303 line 851; a new source shape, no header change: DEF46's PDB_EVIDENCE.txt); the full port of 0x00AD94F0 (216 vs 186);
   DEF45's open NAME_FIXES; the narrow rows' full header ports; F42-1 / F42-2; nf308; campaign runs 4-5; 0x0062A180 + the CWorld rows; 0x0057A28B.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (stock vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers; the R41-1 census; a link test for every stand-in kept;
the post witness stage. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, FLAGS.tsv if any, runs/EXPECTED_MOVES_ALL.tsv (net moves,
header line), and the landing order. End with a short report.
