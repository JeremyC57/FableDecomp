# Agent BEH39 (2026-12-07): the behaviour lane after BEH38

You replace agent BEH38 (its uWT landed, `batches/2026-12-07_landing_beh38_uWT`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH38.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH39`). Workspace
   `$S/w23/agentBEH39` (write only there); worktree `$S/w23/wt_BEH39` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh38_uWT/README.md`** (rulings 1-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH37 record `2026-12-07_landing_beh37_uVE/` (`held_uSK/`); the BEH32 record (ruling 2).
3. **`$S/w23/agentBEH38/`** and `$S/w23/agentBEH37/runs/uSK` (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH38. Header set: BEH38's plus engine/CAnimFilterOf2Groups.h and the CAnimFilterOfGroup header (granted, add-only, includer
proof). Before editing a header not named here, check it is not in BRIEF_DEF32.md's set (NUISystem headers, CCountedPointer.h,
CTCHeroExperience.h, CTCInGameMenu.h) and say which in NOTES. A TABLE_CHANGES line witnessed by a row outside your run goes in
HAND_TABLE_CHANGES.tsv. No `add` line that gives an address a second spelling. Derived `??_E` slot lines are never applied. Never leave a
background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF32 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x0097DA40 self port (template 0x00981410; ahead of its binders is allowed); the for_each family leads (0x0085A960 self, 0x0085A9C0,
   0x00856F80 / 0x00856F00, 0x00856E10).
2. The SetKiller + full OnDie unit (0x00669230 + 0x00663F50; BEH37's held_uSK is current).
3. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first, each with its callee ctor port first (CAnimFilter inline-ctor
   opt-ins; 0x00742710 RN-W2B-1 and 0x00742850 T3 nf455 b2h stay held).
4. 0x009212C0 / 0x0093D180 full ports; 0x00859A20's binders as ports.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
