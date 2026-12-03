# 0x00C51F50 CCodaEAX::SetEAX4Buffer: gates, round 2 (P50EAX, 2026-12-03; HEAD after the p50 PRED landing, tables 02:15:56Z)

Graded on top of UNITS/EAX4 (shadow S: the unit's rows, relabel.tsv and TABLE_CHANGES.tsv applied; the NEW row's object does not
depend on the unit's sources, only on headers, which are unchanged). Round-1 table: evidence/GATES_round1.md.

| gate | result |
|---|---|
| vland non-strict (on UNITS/EAX4) | RELOCATION_MATCH PASS (one RELOC_NAME warning, below) |
| vland strict | RELOC_IDENTITY by the single RELOC_NAME `?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z` -> 0x00C51A20 (label CEAXManager::QueueCommit). Coordinator ruling R-P50EAX-1, DEBT branch: no PDB set names any CODA symbol (UNITS/EAX4/evidence/pdb_grep_c51a20.txt, 0 hits in all six name files), the spelling is already landed there (binder 0x00C52840) and the split stays split_unknown 3 -> 3 (tracker). DEBT F-P50EAX-1 |
| test (R-WFM4-1) | PASS: links the row object; explicit-instantiation access to the private member; instrumented EAX4Source / ProcessChanges stubs; mutations m1, m3, m4, m2b FAIL (round 1; the row is unchanged since) |
| pk_all --leaf --row-length=2288 | `?SetEAX4Source@CCodaEAX` EQ at 0x00C51F00 (a,b; leafref y, reach y), 76 = 76; 0 NEQ |
| purity | genuine |
| name_gate (shadow S, --descriptive) | FAIL (1): that RELOC_NAME only. DESC self, DESC 0x00C51F00, DESC 0x00C68510, DEBT 0x00C51A20 split_unknown (3 spellings, unchanged) |
| definer link | UNITS/EAX4/evidence/link: B (ext + unit + NEW) adds 0 duplicates v A; planted control C adds exactly the predicted 1 |
| tracker (H -> U -> U+NEW, base H at the current HEAD) | U -> U+NEW: 00c51f50 none -> agree_descriptive; 0 moves elsewhere; 0 new or wider splits; 0x00C51A20 split_unknown 3 |
| header changes | none |
| T3_PULL | none |

Land order: UNITS/EAX4 (land_all) first, then this row (verify_and_land), as without the unit the row opens two splits (0x00C51F00,
0x00C68510). FLAGS: base only. CATALOG / DESCRIPTIVE (header line added in round 2).
