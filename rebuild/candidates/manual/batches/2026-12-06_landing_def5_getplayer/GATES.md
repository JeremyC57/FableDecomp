# runs/getplayer -- gates (agent DEF, 2026-12-06)
| gate | HEAD | new |
|---|---|---|
| 0049d850 vland --recheck-landed non-strict | RELOCATION_MATCH PASS (1 WARN) | RELOCATION_MATCH PASS (0 WARN) |
| 0049d850 vland --recheck-landed strict headers + leaf | RELOCATION_MATCH PASS (1 WARN) | RELOCATION_MATCH PASS (0 WARN) |
| pk_all --leaf (evidence/pk_*) | see files | 0 NEQ outside HEAD's own (see README) |
| relocations v table (evidence/relocs_*; removefrominterface also the vtable copy) | - | all bound or in TABLE_CHANGES (literals / vtable+offset as in HEAD) |
| old-spelling census | - | see README |
| tracker dry run (sandbox, no git; HEAD + all four runs) | - | exactly EXPECTED_MOVES.tsv, 0 other moves |
| .drectve head v new | - | equal |
Not run: land_check land/post (coordinator), witness501s, leafcmp.
