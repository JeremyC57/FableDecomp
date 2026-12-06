# runs/gps_hp -- gates (agent DEF4, 2026-12-06, worktree dc8e58e686)
| gate | result |
|---|---|
| vland --recheck-landed HEAD ns / strict | 2 RELOCATION_MATCH PASS / 2 HEADER_POLICY |
| vland --recheck-landed new ns / strict | 2 RELOCATION_MATCH PASS / 2 HEADER_POLICY (RN-DEF3-3) |
| relocation symbols at 0x013B8A98 | HEAD 3 x 2V each; new 4 x 1V each (one in the NOADDR accessor copy), 0 x 2V |
| pk_all --leaf HEAD v new | NEQ 3 / leafref 0 both, identical sets; gained NOADDR accessor copy only |
| .drectve v HEAD | EQUAL (2) |
| strong definers | the leaf only (2) |
| table | no add / delete; HAND rewitness of the 2V line 0x005E41E0 -> 0x0053A0A1 |
| tracker dry run (runwork/trk sandbox of dc8e58e686, base agree_pdb 33,378) | 0 moves = EXPECTED_MOVES.tsv |
| clang pre-check | clean (2) |
| land_check pre (claim DEF) | PASS (evidence/land_check_pre.md) |
| HAND rewitness dry-applied (apply_table --dry, repo 698a071f5a) | rewitness 1, misses 0, multi-target 22 -> 22 (evidence/apply_table_dry.txt) |
