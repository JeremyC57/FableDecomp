# runs/cp (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). 0x0052E9C0 CComponent::ChangePosition (self QAE...MJ -> UAE...M_N) + 0x0055B9F0 CDraggable::ChangePosition (self QAE -> UAE; the base call now binds the UAE self; slot 145 = CHoverable::UpdateHovering). The QAE binder line from 0x00537956 (CList::ChangePosition, not ported) stays, so 0x0052E9C0 moves split_unknown -> split_fixable only: RULINGS_NEEDED line 1.

| row | old self | new self |
|---|---|---|
| 0x0052E9C0 | `?ChangePosition@CComponent@@QAEXABVC2DVector@@MJ@Z` | `?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z` |
| 0x0055B9F0 | `?ChangePosition@CDraggable@NUISystem@@QAEXABVC2DVector@@M_N@Z` | `?ChangePosition@CDraggable@NUISystem@@UAEXABVC2DVector@@M_N@Z` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).
