# Agent BEH41 (2026-12-07): the behaviour lane after BEH40

You replace agent BEH40 (its uFE / uSS landed, `batches/2026-12-07_landing_beh40_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH40.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH41`). Workspace
   `$S/w23/agentBEH41` (write only there); worktree `$S/w23/wt_BEH41` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh40_uFE/README.md`** (rulings 1-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH39 record `2026-12-07_landing_beh39_uCP/README.md` (pool batches); the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH40/`** and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH40. A Leaf in an anonymous namespace is written as the prefix ending at `?A0x` (no build-path hash). Header set: BEH40's plus
CCombatActionBase_STLHelpers.h and CCreatureAction_SummonerSummonInto.h. Before editing a header not named here, check it is not in
BRIEF_DEF34.md's set and say which in NOTES. New pool rows go back in the `batches/pN` form. No `add` line that gives an address a second
spelling. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back. Evidence files hold address
+ mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF34 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The SummonerSummonInto family onto its header: 0x008CB060 / 0x008CC410 (`??_G`, made-up self) / 0x008CC540, and the 0x008C9410 ctor lead.
2. The five remaining 0x0097DA40 forms with the callee ports they need (ctor 0x008CCC70 for 0x0094F640 / 0x0094F730; 0x008C9410 for 0x00961790;
   0x009624D0 / 0x0096FCD0 / 0x0096FF10), then the 0x00859A20 callers.
3. The SetKiller + full OnDie unit (0x00669230 + 0x00663F50).
4. The behaviour pool (`$S/w23/beh_unlanded.tsv`, 57 rows), cheapest-unblocked first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
