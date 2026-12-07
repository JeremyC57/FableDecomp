# Agent BEH36 (2026-12-07): the behaviour lane after BEH35

You replace agent BEH35 (its uSC / uMB / uEV landed, `batches/2026-12-07_landing_beh35_*`: T3 nf296 unit 4 closed; your worktree HEAD is the
later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH35.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH36`). Workspace
   `$S/w23/agentBEH36` (write only there); worktree `$S/w23/wt_BEH36` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh35_uSC/README.md`** (rulings 1-5, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH32 record `2026-12-07_landing_beh32_uUA/README.md` (ruling 2).
3. **`$S/w23/agentBEH35/`** (NOTES.md, tools/ incl. gsubfr.sh), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`
   (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH35. A TABLE_CHANGES line whose witness is a row outside your run goes in HAND_TABLE_CHANGES.tsv (land_scripted refuses it).
Header set: BEH35's plus CTCCombat.h and NEntityEvents_CEventReceivedItem.h. Before editing a header not named here, check it is not in
BRIEF_DEF29.md's set (incl. CCountedPointer.h) and say which in NOTES. Derived `??_E` slot lines are never applied. Measure EXPECTED_MOVES
after your relabel.tsv and with the derived lines that would really apply. Evidence files hold address + mnemonic only. **Every** grade,
compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF29 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x00858CC0 port onto `?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z` (moves 0x006644F0; the T3 nf310 line for
   binder 0x008C2810: name it in RULINGS_NEEDED); 0x0095B280 / 0x009212C0 ports (move 0x006EDC50 / 0x0085F3E0 / 0x0085F600).
2. 0x00669230 (SetKiller, verify the PDB spelling), 0x008FD010 IsStopping (return type = port), 0x0093D180 full port.
3. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first, each with its callee ctor port where the landed self takes `CThing*`
   for the PDB `CThing&` (0x00742710 RN-W2B-1 and 0x00742850 T3 nf455 b2h stay held).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
