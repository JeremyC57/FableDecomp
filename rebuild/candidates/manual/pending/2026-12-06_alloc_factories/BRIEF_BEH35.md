# Agent BEH35 (2026-12-07): the behaviour lane after BEH34

You replace agent BEH34 (its uMN / uIS / uES / uPW landed, `batches/2026-12-07_landing_beh34_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH34.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH35`). Workspace
   `$S/w23/agentBEH35` (write only there); worktree `$S/w23/wt_BEH35` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh34_uMN/README.md`** (rulings 1-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / HEADER_REQUESTS.tsv; the BEH32 record `2026-12-07_landing_beh32_uUA/README.md` (ruling 2).
3. **`$S/w23/agentBEH34/`** (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH34. Header set: BEH34's plus **engine/NEntityEvents_CEventSoldItem.h** and **engine/CCreatureActionBase.h** (granted for
0x006644F0; add-only, includer proof). Before editing a header not named here, check it is not in BRIEF_DEF28.md's set and say which in
NOTES. Derived `??_E` slot lines are never applied: leave them out of EXPECTED_MOVES. Measure EXPECTED_MOVES after your relabel.tsv and with
the derived lines that would really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF28 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x006644F0 CThingCreatureBase::SetCurrentAction full port on CCreatureActionBase.h (T3 nf310 line for binder 0x008C2810: name it in
   RULINGS_NEEDED for a set-aside).
2. 0x0093E5E0 / 0x0096EE90 ported to bind `?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ` (closes T3 nf296 0x006621a0 unit 4).
3. The CEventSoldItem / CEventReceivedItem family: 0x00811040 dtor `UAE`, 0x00811E90 `??_G`, 0x0084AE80 CEventReceivedItem ctor (the uES recipe).
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first, each with its callee ctor port where the landed self takes
   `CThing*` for the PDB `CThing&` (0x00742710 RN-W2B-1 and 0x00742850 T3 nf455 b2h stay held).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
