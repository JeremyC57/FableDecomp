# runs/deletecomponents -- gates (agent DEF, 2026-12-06, round six, worktree 478e3f6186)
| gate | result |
|---|---|
| vland --recheck-landed HEAD ns / strict | RELOCATION_MATCH PASS (RELOC_NAME on the made-up global) / HEADER_POLICY |
| vland --recheck-landed new ns / strict | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS, 0 WARN |
| relocation-symbol check (evidence/relocs_0059c8ae.tsv) | all 4 bound |
| apply_table --dry, TABLE_CHANGES and HAND_TABLE_CHANGES (repo root and worktree) | 0 misses, 0 new multi-target |
| land_check pre (claim DEF) | PASS (lc/r6_deletecomponents/REPORT_pre.md) |
| tracker dry run (runwork/trk6) | exactly EXPECTED_MOVES.tsv |
| hdrcheck2 | no header change |
| pk_all --leaf / .drectve / strong definers (evidence/pk_new_*, drectve_*, definers_*) | see README / NOTES round six (0 NEQ outside the 0x00488D10 TU's own pick-any; strong = leaf only, thin rows also ?InitInterfaces) |
