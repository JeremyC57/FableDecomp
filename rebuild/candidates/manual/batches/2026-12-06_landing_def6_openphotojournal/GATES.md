# runs/openphotojournal -- gates (agent DEF, 2026-12-06, round six, worktree 478e3f6186)
| gate | result |
|---|---|
| vland --recheck-landed HEAD ns / strict | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS |
| vland --recheck-landed new ns / strict | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS (WARN: only STANDIN_LEAF on the catalog name relabel.tsv fixes, if any) |
| relocation-symbol check (evidence/relocs_*) | every relocation bound or added in TABLE_CHANGES |
| apply_table --dry (repo root and worktree) | 0 misses, 0 new multi-target (evidence/apply_table_dry.txt) |
| land_check pre (claim DEF) | PASS (lc/r6_openphotojournal/REPORT_pre.md) |
| tracker dry run (runwork/trk6, git() stubbed) | exactly EXPECTED_MOVES.tsv |
| pk_all --leaf / .drectve / strong definers (evidence/pk_new_*, drectve_*, definers_*) | see README / NOTES round six (0 NEQ outside the 0x00488D10 TU's own pick-any; strong = leaf only, thin rows also ?InitInterfaces) |
