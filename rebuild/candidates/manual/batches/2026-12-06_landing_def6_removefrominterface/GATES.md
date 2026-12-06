# runs/removefrominterface -- gates (agent DEF, 2026-12-06, round six, worktree 478e3f6186)
| gate | HEAD | new |
|---|---|---|
| 00a0d2d0 vland --recheck-landed non-strict | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS (0 WARN) |
| 00a0d2d0 strict headers + leaf | LEAF_MISMATCH(?RemoveFromInterface@CAInputProcess_Methods@@QAEXXZ) PASS | RELOCATION_MATCH PASS (0 WARN) |
| 00a0d3d0 non-strict | RELOCATION_MATCH PASS (2 WARN) | RELOCATION_MATCH PASS (0 WARN) |
| 00a0d3d0 strict | HEADER_POLICY | RELOCATION_MATCH PASS (0 WARN) |
| 0048cec0 non-strict | RELOCATION_MATCH PASS (RELOC_NAME on the census stand-in) | RELOCATION_MATCH PASS (STANDIN_LEAF: catalog name, fixed by relabel.tsv) |
| 0048cec0 strict | HEADER_POLICY | RELOCATION_MATCH PASS (same catalog WARN) |
| 0048cea0 non-strict | RELOCATION_MATCH PASS (RELOC_NAME) | RELOCATION_MATCH PASS (RELOC_NAME / STANDIN_LEAF: both the catalog names relabel.tsv fixes) |
| 0048cea0 strict | HEADER_POLICY | RELOCATION_MATCH PASS (same catalog WARNs) |
| relocation-symbol check (evidence/relocs_*) | - | every leaf relocation bound, or in TABLE_CHANGES (0048cea0 -> 0048cec0), or vtable+offset as in round five |
| census (evidence/census_objects.txt) | 4 spellings at 00a0d3d0 | 1 spelling |
| apply_table --dry (repo root and worktree) | - | delete 4, add 7, 0 misses, 0 new multi-target |
| tracker dry run (runwork/trk6, git() stubbed) | agree_pdb 33,363 | exactly EXPECTED_MOVES.tsv (3 moves), agree_pdb 33,366 |
Not run: land_check (stops at the T3 hold; stale checked by hand: orig/ equals the root, head/payload.json is a fresh recheck), witness501s, leafcmp.
Definers: the two new thin rows add no definer of their own (the included TU is the one 0x0048B560 / 0x0048B600 already land).
| pk_all --leaf / .drectve / strong definers (evidence/pk_new_*, drectve_*, definers_*) | see README / NOTES round six (0 NEQ outside the 0x00488D10 TU's own pick-any; strong = leaf only, thin rows also ?InitInterfaces) |
