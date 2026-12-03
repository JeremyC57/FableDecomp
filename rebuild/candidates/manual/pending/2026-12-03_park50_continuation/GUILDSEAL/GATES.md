# GUILDSEAL gates (P50AUDIT, 2026-12-03, HEAD after the p50-QUESTBAR landing, no LANDING_IN_PROGRESS at any counted grade)

| gate | HEAD | new (header overlay + row + test) |
|---|---|---|
| vland non-strict | RM PASS (audit) | RELOCATION_MATCH PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS |
| leaf / .drectve | - | 1182 bytes raw EQUAL, 75 relocations same offsets / types / symbols; .drectve EQUAL |
| object symbols | 70 defined | the same 70 defined and the same undefined symbols |
| test | PASS | PASS (prelude mirrored) |
| purity | genuine | genuine (no optimize pragma before an include; header block marked scaffolding) |
| pk_all --leaf | test EQ 00410de0 63; HasTC EQ 004118c0 58; 0 NEQ | identical verdicts; 0 NEQ; only NOADDR n/n copies change size (__stl_throw_out_of_range, CWideStringData ==, SetLevelUpGraphic) |
| name_gate | FAIL (2): 0040f020, 0042b467 pre-existing splits (R-WFM4-4 / R-WM4TFM-1 debt as audited) | FAIL (2): the same two lines only |
| header add-only | - | 0 removed lines; patch --dry-run applies |
| includer closure | - | 0064b1ac, 0064b8b3 (all other includers): OBJ EQUAL |
| definer link | same defined symbol set as HEAD: 0 new definitions, 0 new duplicates | - |
| table | no changes (same relocation symbols) | - |
| tracker (base = my H at the current HEAD) | - | 0 moves, 0 new or wider splits (EXPECTED_MOVES empty, written first) |
| laymove | no modelled layout changes | - |
