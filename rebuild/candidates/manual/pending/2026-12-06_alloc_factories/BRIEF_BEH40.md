# Agent BEH40 (2026-12-07): the behaviour lane after BEH39

You replace agent BEH39 (its uCP and four pool Allocs landed, `batches/2026-12-07_landing_beh39_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH39.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH40`). Workspace
   `$S/w23/agentBEH40` (write only there); worktree `$S/w23/wt_BEH40` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh39_uCP/README.md`** (rulings 1-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH38 record `2026-12-07_landing_beh38_uWT/README.md`; the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH39/`** (NOTES.md, tools/ incl. pooltri2.py), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH39. New pool rows are handed back in the `batches/pN` form BEH39 used (payload.json with inline sources, rows.tsv, spec.tsv,
SELF_SYMBOLS.tsv, PK_post.tsv, VERDICTS.tsv) plus the strict-grade, relocsym, vtgate2, pk and includer evidence; the coordinator adds the
manifest lines and lands them with `vland --land`. Header set: BEH39's plus **a new shared header for the Dinkumware `std::_List_val` /
`_List_const_iterator` models** (name it in the existing engine/ style; move 0x00857D10's row-local models onto it in the same run).
Before editing a header not named here, check it is not in BRIEF_DEF33.md's set and say which in NOTES. No `add` line that gives an address
a second spelling. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back. Evidence files
hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF33 runs at the
same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The for_each family on the new shared header: 0x00857D10 moved onto it, 0x0085A960 self, binders 0x00856F80 / 0x00856F00, the twin
   0x0085A9C0.
2. The 0x0097DA40 binders (six made-up forms, 16 callers) and the 0x00859A20 callers, as ports.
3. The SetKiller + full OnDie unit (0x00669230 + 0x00663F50).
4. The behaviour pool (`$S/w23/beh_unlanded.tsv`, 57 rows), cheapest-unblocked first, with the slot ports that unblock them (0x0090CB80,
   0x00953FE0, 0x00939060) and the CAnimFilter ctor ports.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
