# runs/s1 (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). 8 small selves (empty hooks, setter/getter stand-ins, ChangeZoom/ChangeColour, HasChild, ResetState); no table change. Relabel: 0x0041C580 vfunc_7 -> SetPreventObserving, 0x0053FC00 vfunc_144 -> GetScrollingSpeed (module NUISystem::CScrollingViewport), 0x005309E0 / 0x0052E6B0 module -> NUISystem::CComponent where it differs.

| row | old self | new self |
|---|---|---|
| 0x0041C640 | `?sub_0041c640@@YIXXZ` | `?OnActivate@CChangingStateComponent@NUISystem@@MAEXXZ` |
| 0x0041C650 | `?OnDeactivate@CChangingStateComponent@@QAEXXZ` | `?OnDeactivate@CChangingStateComponent@NUISystem@@MAEXXZ` |
| 0x0041C580 | `?Set@T@@QAEXD@Z` | `?SetPreventObserving@CObserver@NUISystem@@UAEX_N@Z` |
| 0x0053FC00 | `?Get@T@@QAEMXZ` | `?GetScrollingSpeed@CScrollingViewport@NUISystem@@UAEMXZ` |
| 0x0052EBB0 | `?ChangeZoom@CComponent@@QAEXABVC2DVector@@M_N@Z` | `?ChangeZoom@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z` |
| 0x0052EC60 | `?ChangeColour@CComponent@@QAEXABVCRGBColour@@M_N@Z` | `?ChangeColour@CComponent@NUISystem@@UAEXABVCRGBColour@@M_N@Z` |
| 0x005309E0 | `?HasChild@CComponent@@UAE_NPAU1@@Z` | `?HasChild@CComponent@NUISystem@@UBE_NPAV12@@Z` |
| 0x0052E6B0 | `?CComponent_ResetState@@YIXPAUCComponent@@@Z` | `?ResetState@CComponent@NUISystem@@UAEXXZ` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).
