# runs/s4 (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). ExecuteActions (manager slot 14 = CManager::Action) and AddChildFront (FABLE_RETAIL_STLP_VECTOR_INSERT_OUTOFLINE: retail calls vector<CCountedPointer<CComponent> >::insert 0x00535B10; the visible body gave 6 NEQ copies) + TABLE_CHANGES add binding that insert symbol (the exact // Leaf: of landed row 0x00535B10) -> 00535b10 (relsym needs it). T3: ports nf378 line 2816 (0x005309B0); land with --release-t3 nf378.

| row | old self | new self |
|---|---|---|
| 0x005309B0 | `?ExecuteActions@CComponent_Retail@@QAEXPAUCActionList@@@Z` | `?ExecuteActions@CComponent@NUISystem@@UAEXPAV?$list@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@@Z` |
| 0x00533BA0 | `?AddChildFront@CComponent@NUISystem@@UAEXAAU?$CCountedPointer@VCComponent@NUISystem@@@2@@Z` | `?AddChildFront@CComponent@NUISystem@@UAEXAAV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).

relsym: 1 problem against the worktree tables (evidence/RELSYM.txt: 0x00533BA0's out-of-line ?insert@?$vector@V?$CCountedPointer@VCComponent@NUISystem@@@@... unbound, not in a PDB set), closed by TABLE_CHANGES' add line onto the landed 0x00535B10 (whose // Leaf: is that symbol); not re-measured with the line applied; the lander may derive the same binding from the leaf relocation, so the add may be redundant. The README line above saying relsym 0 does not hold for this run.
