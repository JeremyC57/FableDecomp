# runs/b1 (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). ONE UNIT: 0x0052C780 CChangingStateComponent::InternalChanged (self QAEJ -> UAE_N) + 0x00554110 CMorphingSprite::InternalChanged (self UAEXXZ -> UAE_NXZ, the spelling the landed ??_E / ??_G rows 0x00555120/30/40 already emit) + TABLE_CHANGES delete of the row-local binder ?InternalChanged@CSprite@NUISystem@@UAEXXZ -> 0052c780 (sole emitter 0x00554110). Together 0x0052C780 goes split_unknown -> agree_pdb; split, the address keeps two spellings.

| row | old self | new self |
|---|---|---|
| 0x0052C780 | `?InternalChanged@CChangingStateComponent@@QAEJXZ` | `?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ` |
| 0x00554110 | `?InternalChanged@CMorphingSprite@NUISystem@@UAEXXZ` | `?InternalChanged@CMorphingSprite@NUISystem@@UAE_NXZ` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).

WARN (strict, new): 0x00554110 RELOC_NAME (?InternalChanged@CChangingStateComponent@NUISystem@@UAE_NXZ -> 0x0052C780 labelled `vfunc_138`); this run's relabel.tsv names 0x0052C780 InternalChanged. No RELOC_IDENTITY.
