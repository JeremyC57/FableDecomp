# Agent BEH34 (2026-12-07): the behaviour lane after BEH33

You replace agent BEH33 (its uMC / uCG / uSH / uWB landed, `batches/2026-12-07_landing_beh33_*`: T3 nf305 closed; your worktree HEAD is the
later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH33.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH34`). Workspace
   `$S/w23/agentBEH34` (write only there); worktree `$S/w23/wt_BEH34` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh33_uMC/README.md`** (rulings, the open list) and its AGENT_NOTES.md (recipe
   note: `tools/dd.sh` strips x87 `st(n)` indices, so byte-compare with cmp.sh) / HELD.tsv / NAME_FIXES.tsv; the BEH32 record
   `2026-12-07_landing_beh32_uUA/README.md` (ruling 2).
3. **`$S/w23/agentBEH33/`** (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH33 (ruling 2 of landing beh32: R522-7 in place covers name / access / qualifiers only; a T3 line that names your row for a reason
your change does not touch goes to RULINGS_NEEDED with its line number). Header set: BEH33's plus CTCInventoryItem.h and CTCStockItem.h.
Before editing a header not named here, check it is not in BRIEF_DEF28.md's set and say which in NOTES. Measure EXPECTED_MOVES after your
relabel.tsv and with the derived lines that would really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and
land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. The DEF lane runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The stand-in selves `PRIORITY beh34`: 0x006621A0 `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ`, 0x0084AF30 the CEventSoldItem reference
   ctor, 0x005D9050 GetMaxNumberOfItems (PDB spelling from the sets; check every binder).
2. Full ports of 0x006AD9D0 / 0x006644F0 (debt; 0x006644F0 needs T3 nf310 set aside: say so in RULINGS_NEEDED).
3. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first (0x00742710 RN-W2B-1 and 0x00742850 T3 nf455 b2h stay held).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
