# runs/s2 (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). 6 selves (ChangedStateLastUpdate, IsZoomIndependent, ChangeZoomDelta, GetRenderLayer, FindComponent, HasStateInChildren) + TABLE_CHANGES delete of the made-up binder ?IsIndependentByDefault40@CChangingStateComponent@@QAE_NXZ -> 0052f1b0 (its only emitter was 0x0052C8B0, which now calls ?IsZoomIndependent@CComponent@NUISystem@@UBE_NXZ). T3: ports nf378 lines 2813 (0x0052EC20) and 2814 (0x0052F3E0); closes the reason of nf303 line 555 (0x0052F1B0's made-up binder; 0x0052F1B0 is not a run row, so the coordinator closes that line by hand). Land with --release-t3 nf378.

| row | old self | new self |
|---|---|---|
| 0x0041C5E0 | `?ChangedStateLastUpdate@CChangingStateComponent@@QAEJXZ` | `?ChangedStateLastUpdate@CChangingStateComponent@NUISystem@@UAE_NXZ` |
| 0x0052C8B0 | `?IsStateFlag40Independent@CChangingStateComponent@@QAE_NXZ` | `?IsZoomIndependent@CChangingStateComponent@NUISystem@@UBE_NXZ` |
| 0x0052EC20 | `?ChangeZoomDelta@CComponent_Retail@@UAEXABVC2DVector@@JJ@Z` | `?ChangeZoomDelta@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z` |
| 0x0052F3E0 | `?GetRenderLayer@CComponent_Retail@@UAEJXZ` | `?GetRenderLayer@CComponent@NUISystem@@UBEJXZ` |
| 0x005304C0 | `?FindComponent@CComponent@@UAEPAU1@PAU1@@Z` | `?FindComponent@CComponent@NUISystem@@UAEPAV12@PAV12@@Z` |
| 0x00530530 | `?HasStateInChildren@CComponent@@UAE_NK@Z` | `?HasStateInChildren@CComponent@NUISystem@@UAE_NK@Z` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).

WARN (strict, new): 0x0052C8B0 STANDIN_LEAF (the catalog name IsStateFlag40Independent; relabel.tsv makes it IsZoomIndependent). No RELOC_IDENTITY in any grade. Evidence trimmed to this run's six rows after the regroup (0x0052C780 -> runs/b1, 0x0052E9C0 -> runs/cp; their own evidence is there; s2's grades were taken with all eight rows).
