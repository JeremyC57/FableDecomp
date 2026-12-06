# runs/s3 (agent DEF19, 2026-12-06): PRIORITY def20, the NUISystem slot family

land_scripted run dir, worktree wt_DEF19 (HEAD e43d3eaaab). 5 finders (FindFirstChildOfType, FindFirstChildOfTypeNonRecursive, FindChild, FindChildForward, FindChildNonRecursive). The CCharString rows define FABLE_RETAIL_CCHARSTRING (retail inline ==); 0x005308F0 also FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (register shape). pk at HEAD had 1 NEQ on 0x00530780 / 0x00530830; now 0. T3: ports nf378 line 2815 (0x00530460); land with --release-t3 nf378.

| row | old self | new self |
|---|---|---|
| 0x00530460 | `?FindFirstChildOfType@CComponent_Retail@@UAEPAU1@J@Z` | `?FindFirstChildOfType@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z` |
| 0x00530610 | `?FindFirstChildOfTypeNonRecursive@CComponent@@QAEPAU1@J@Z` | `?FindFirstChildOfTypeNonRecursive@CComponent@NUISystem@@UAEPAV12@W4EType@2@@Z` |
| 0x00530780 | `?FindChild@CComponent@@UAEPAU1@VCCharString@@@Z` | `?FindChild@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z` |
| 0x00530830 | `?FindChildForward@CComponent@@UAEPAU1@VCCharString@@@Z` | `?FindChildForward@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z` |
| 0x005308F0 | `?FindChildNonRecursive@CComponent@@QAEPAU1@VCCharString@@@Z` | `?FindChildNonRecursive@CComponent@NUISystem@@UAEPAV12@VCCharString@@@Z` |

Checks (evidence/): strict vland (LANDVERIFY_STRICT_HEADERS + STRICT_LEAF) MATCH / RELOCATION_MATCH PASS for every row; pk vs HEAD 0 new NEQ;
relsym 0 problems; no ??_7 emitted (vtgate: 0 vftables); ppcheck same (worktree = repo headers); stale 0 (orig/ = repo rows); land_check pre:
evidence/land_check_pre.txt (claim stage: the coordinator's DEF19 line) + land_check_rest.txt. Tests: the HEAD host models (made-up names in
them renamed), each prints its registered PassPattern. EXPECTED_MOVES.tsv: measured with all eight runs' SELF_SYMBOLS / TABLE_CHANGES /
relabel applied and the derived slot lines slotscreen keeps (../../DERIVED_APPLICABLE.tsv).
