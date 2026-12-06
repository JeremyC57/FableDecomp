# runs/runtextcommand -- gates (agent DEF, 2026-12-06)
| gate | HEAD | new |
|---|---|---|
| 009ec710 vland --recheck-landed non-strict | RELOCATION_MATCH PASS (3 WARN) | RELOCATION_MATCH PASS (0 WARN) |
| 009ec710 vland --recheck-landed strict headers + leaf | HEADER_POLICY - (3 WARN) | RELOCATION_MATCH PASS (0 WARN) |
| pk_all --leaf (evidence/pk_*) | see files | 0 NEQ outside HEAD's own (see README) |
| relocations v table (evidence/relocs_*; removefrominterface also the vtable copy) | - | all bound or in TABLE_CHANGES (literals / vtable+offset as in HEAD) |
| old-spelling census | - | see README |
| tracker dry run (sandbox, no git; HEAD + all four runs) | - | exactly EXPECTED_MOVES.tsv, 0 other moves |
| .drectve head v new | - | equal |
Not run: land_check land/post (coordinator), witness501s, leafcmp.
