# Agent DEF39 (2026-12-07): the def lane after DEF38

You replace agent DEF38 (its sa / sb / sm / mg / ov / mt / ie2 landed, `batches/2026-12-07_landing_def38_*`; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF38.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF39`). Workspace
   `$S/w23/agentDEF39` (write only there); worktree `$S/w23/wt_DEF39` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def38_sa/README.md`** (R38-1 to R38-4, F38-1 to F38-3, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv / FLAGS.tsv; the DEF37 record `2026-12-07_landing_def37_ab/README.md`.
3. **`$S/w23/agentDEF38/`** (NOTES.md, gen/, runs/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (incl. vtmi.py).

## Rules you inherit
As BRIEF_DEF38. Header set: DEF38's. CWorld.h and CThingManager.h stay with the BEH lane. Before editing any other header, check it is not
in BRIEF_BEH47.md's set and say which in NOTES. A narrow port (R37-2 / R38-1) must fail strict headers no new way; say so per row. A T3
line your run retires goes in T3_PULL.tsv with the exact line; never write a landed address in `0x` form in a proposed T3 line. A
relabel.tsv has no header line. Never use pkill. Never propose a table line binding a made-up spelling. Derived `??_E` slot lines are never
applied. Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile,
hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. BEH47 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **F38-2 / F38-3:** the outside stand-in binders of 0x005BC66F / 0x005BF4ED / 0x005BFB01 (they leave split_fixable), and 0x0057832D's
   CBase table (1 slot against retail's 4) with its primary table's row-local spellings.
2. The CTCInventoryAbilities dtor 0x005F3CFE (T3 nf334) with its three member-dtor selves first; 0x005792BF `list<CSliderAnimator>` ctor
   (DEF38's two attempts in HELD.tsv).
3. The primary bases of 0x004E7CC3 / 0x00606D20 (T3 nf308); the full header ports of the narrow rows (R38-1 debt), cheapest first.
4. Campaign run 4 (0x0047E07F, full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (vtmi.py for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
