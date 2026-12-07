# Agent DEF30 (2026-12-07): the def lane after DEF29

You replace agent DEF29 (its su / rs landed, `batches/2026-12-07_landing_def29_*`; ss held under R29-2; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF29.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF30`). Workspace
   `$S/w23/agentDEF30` (write only there); worktree `$S/w23/wt_DEF30` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def29_su/README.md`** (rulings R29-1 / R29-2, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / `held_ss/`; the DEF27 / DEF28 records it builds on.
3. **`$S/w23/agentDEF29/`** (NOTES.md, runs/ss, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF29. A gained NEQ pick-any copy at a table address holds a row unless symeq shows it identical to a copy a landed object carries,
or the /Os-owner recipe (R-LINKORDER-1: land the owner, write the record, show a retail-order VC7.1 link keeps the owner's copy, DEBT lines)
covers it. Header set: DEF29's (NUISystem headers, CCountedPointer.h add-only). Before editing a header not in your set, check it is not in
BRIEF_BEH36.md's set and say which in NOTES. Derived `??_E` slot lines are never applied. No descriptive line for a plain std:: spelling.
Measure EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really apply. Evidence files hold address + mnemonic
only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH36 runs at the
same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. NAME_FIXES respells: 0x0053E8B0 `CMenuEntry::GetActions`, 0x00535FBE `ShareData` of CCountedPointer<CListArrow>, 0x0053C94A / 0x0053C965
   STLport `_List_base` selves.
2. SaveState 0x0053852B (R29-2): a loop form whose `_M_decr` copy is identical to a landed one, or the owner of 0x0041C7B0 by the /Os-owner
   recipe; else leave it held.
3. 0x00587A41 DeleteMenuComponents, 0x0053D200 CMenuEntry::ProcessEvent, 0x0053DDD0 CMenuEntry::GoBackwards (reuse GETACTIONS).
4. Campaign runs 4-5 as full ports (0x0047E07F, 0x0056BE00, 0x00625ED0); then 0x0062A180 and the CWorld rows (CWorld.h: HEADER_REQUESTS).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
