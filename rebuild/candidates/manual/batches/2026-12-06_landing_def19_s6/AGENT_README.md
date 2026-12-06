# runs/s6 (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). AddActionIAmParamOf over the add-only opt-in FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF (HEADERS/engine/NUISystem_CComponent.h; NUISystem_CComponent_ACTIONSIAMPARAMOF.diff). hdrcheck2: CHANGED default=same[920], every pre-existing macro =same, only the new macro DIFF; the 640 landed includers preprocess identically with and without the overlay (0 differing); the static asserts are FABLE_STATIC_ASSERT_AT-pinned already.

| row | old self | new self |
|---|---|---|
| 0x00531E50 | `?AddActionIAmParamOf@CComponent@NUISystem@@UAEXAAU?$CCountedPointer@VCAction@NUISystem@@@2@@Z` | `?AddActionIAmParamOf@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).
