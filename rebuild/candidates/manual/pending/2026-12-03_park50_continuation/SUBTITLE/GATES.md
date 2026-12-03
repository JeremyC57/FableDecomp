# SUBTITLE gates (P50AUDIT, 2026-12-03, HEAD after the p50-QUESTBAR landing, no LANDING_IN_PROGRESS at any counted grade)

| gate | HEAD | new (header overlay + row + test) |
|---|---|---|
| vland non-strict | RM PASS (audit) | RELOCATION_MATCH PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS |
| leaf / .drectve | - | 1094 bytes raw EQUAL, 59 relocations same; .drectve EQUAL |
| whole object (objeq.py) | - | OBJ EQUAL |
| test | PASS | PASS (prelude mirrored) |
| purity | genuine | genuine (row: no optimize pragma before an include; header block marked scaffolding) |
| pk_all --leaf | IsSubtitlingEnabled EQ 0048db35 17 = 17, 0 NEQ | identical |
| name_gate | PASS (DEBT 013b838c pre-existing) | PASS (same) |
| header add-only | - | 0 removed lines in HEADERS_SUBTITLE.diff; patch --dry-run applies to the current header |
| includer closure | - | 0048e062, 0048faa0, 00493281, 0088f890 (every other SUBTITLING includer): OBJ EQUAL; the 72 non-SUBTITLING includers cannot see the change |
| definer link | object identical: 0 new definitions, 0 new duplicates | - |
| table | no changes | - |
| tracker (base = my H at the current HEAD) | - | 0 moves, 0 new or wider splits (EXPECTED_MOVES empty, written first) |
| laymove | no modelled layout changes (the opt-in adds no member) | - |
