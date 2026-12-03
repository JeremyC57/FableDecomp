# QUESTBAR gates (P50AUDIT, 2026-12-03, HEAD after the p50-FUNCLET landing, tables 01:57:43Z, no LANDING_IN_PROGRESS at any grade)

| gate | HEAD | new |
|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS (audit) | RELOCATION_MATCH PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS |
| leaf HEAD v new | - | 2593 bytes raw EQUAL, 56 relocations same offsets / types / symbols; .drectve EQUAL |
| whole object (objeq.py) | - | OBJ EQUAL (sections, relocations, symbols) |
| test | PASS | PASS (HEAD test, unchanged) |
| purity | retail_asm (GFFloatToLongFloor shared helper, FABLE_PORTABLE twin) | retail_asm, unchanged; no __asm / naked / _emit / volatile in row or test |
| pk_all --leaf (strict object) | 0 NEQ | 0 NEQ, line-for-line identical to HEAD's |
| name_gate | FAIL (1) 004365b0 split_unknown (pre-existing, R-WFM4-4 debt) | FAIL (1), identical line; no new FAIL |
| strict header check | - | the row no longer defines a header function itself |
| definer link | object identical to HEAD: 0 new definitions, 0 new duplicates (no link needed: identical object set) | - |
| table | no binding changes | - |
| tracker (base = my H record at the current HEAD) | - | 0 moves, 0 new or wider splits (EXPECTED_MOVES empty, written first) |
| headers | none | - |
| T3 / holds / claims | none / none / B `done` | - |
