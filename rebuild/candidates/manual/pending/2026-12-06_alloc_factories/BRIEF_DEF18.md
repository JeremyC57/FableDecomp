# Agent DEF18 (2026-12-06): the def lane after DEF17

You replace agent DEF17 (its d18 landed with the c1 census, `batches/2026-12-06_landing_def17_d18`; your worktree HEAD is that commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF17.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF18`). Workspace
   `$S/w23/agentDEF18` (write only there); worktree `$S/w23/wt_DEF18` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def17_d18/README.md`** (rulings, follow-ups), its AGENT_NOTES.md and
   **c1_census/** (the 0x013B8A98 / 0x013B8AAC emitter census and retail xrefs); DEF15's five-run plan in `..._def15_orm/AGENT_NOTES.md`.
3. **`$S/w23/agentDEF17/`** (NOTES.md, HELD.tsv, held/0062ae50, runs/d18b), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_DEF17. Header set: DEF17's plus **engine/COpinionReactionManager.h** (add-only). stlport/fable_containers.h is no longer yours (your
`_List_base` block landed); BEH21 may hand back a `_BITSET_CTOR` diff there. Before editing a header not in your set, check it is not in
BRIEF_BEH21.md's set and say which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with only the derived lines that slotscreen
would keep (a derived line onto an address whose self is another spelling is not applied). A respelt row's test prints its registered
PassPattern. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH21 runs
at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def19`:** 0x00678250's self onto the shared list; 0x004AC800 ~COpinionReactionManager port (so 0x004AB420 has one spelling).
2. **0x013B8A98 / 0x013B8AAC campaign run 2:** the def8 viewport run (4 rows) from DEF15's plan, emitters from the retail scan.
3. The CWorld tier-1b rows: 0x0062A180 (never run), 0x0062AE50 (DEF17's draft: 132 v 126, register choice), 0x0062D190.
4. If context remains: small tier-1b quest-script rows from `$S/w23/t1b_unlanded.tsv`, smallest first, none over 1,500 bytes.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7`; hdrcheck2 `=same`
plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own PIDs. Hand back per
run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short
report.
