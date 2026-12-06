# runs/getdatapackage -- gates (agent DEF2, 2026-12-06, worktree 4ee81c6689)
| gate | result |
|---|---|
| vland --recheck-landed HEAD strict | LEAF_MISMATCH (prefix leaf `CopyToBuffer`) PASS |
| vland --recheck-landed new ns / strict | MATCH PASS / MATCH PASS; WARN STANDIN_LEAF (catalog label; relabel.tsv) |
| relocation-symbol check | no relocations |
| land_check pre (claim DEF) | PASS (lc/getdatapackage/REPORT_pre.md) |
| tracker dry run (runwork/trk, with relabel.tsv) | exactly EXPECTED_MOVES.tsv (split_fixable -> agree_pdb) |
| hdrcheck2 | CGameEventDataPackage.h CHANGED, default=same, every pre-existing macro =same |
| pk_all --leaf | no copies, 0 NEQ |
| .drectve HEAD v new | EQUAL |
| strong definers | the leaf only |
