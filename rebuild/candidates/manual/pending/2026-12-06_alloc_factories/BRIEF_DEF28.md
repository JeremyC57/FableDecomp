# Agent DEF28 (2026-12-07): the def lane after DEF27

You replace agent DEF27 (its lr landed, `batches/2026-12-07_landing_def27_lr`; runs r4 / r5 held; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF27.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF28`). Workspace
   `$S/w23/agentDEF28` (write only there); worktree `$S/w23/wt_DEF28` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def27_lr/README.md`** (rulings R27-1 to R27-3, the open list) and its
   AGENT_NOTES.md / NAME_FIXES.tsv (the 22 CONFLICT slots) / HELD.tsv / `held_r4_r5/`; the BEH32 record
   `2026-12-07_landing_beh32_uUA/README.md` (ruling 2).
3. **`$S/w23/agentDEF27/`** (NOTES.md, runs/, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF27. **R522-7 in place covers name / access / qualifiers only**; a new row-local class where a shared header exists, or a
rewritten body, is a port (landing def27 R27-3). A row that needs a non-catalog compile flag (/Gr etc.) lists it in FLAGS.tsv with the retail
evidence (R27-1); land_check pre runs on the catalog flags. Header set: DEF27's. Before editing a header not in your set, check it is not in
BRIEF_BEH34.md's set and say which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with only the derived lines that will really
apply. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS`
exists. Keep the workspace small. The BEH lane runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The 22 CList vftable CONFLICT slot owners (respell each landed self to its PDB name; NAME_FIXES.tsv of landing def27), then the CList
   `??_G` 0x0053CFA6 with its adjustors 0x0053CE87 / 0x0053CE8F, and the CList ctor 0x0053B63E port (drops the made-up `?CList*VTable` names).
2. Campaign run 3 rest: 0x0053852B, 0x00587A41, 0x0053D200, 0x0053DDD0.
3. Campaign runs 4-5 as full ports (0x0047E07F, 0x0056BE00, 0x00625ED0) onto the shared headers, if the CTCInGameMenu.h vector model allows.
4. 0x0062A180; the CWorld rows 0x0062D3D0 / 0x0062BB70 / 0x0062B8E0 / 0x0062AE50 (CWorld.h is the BEH lane's: HEADER_REQUESTS).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv and the landing order. End with a short report.
