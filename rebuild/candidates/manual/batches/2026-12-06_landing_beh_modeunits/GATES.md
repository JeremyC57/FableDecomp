# runs/modeunits -- gates (round five: 31 rows; the u3 / 0x0073FCE0 lines below no longer apply)
# (agent BEH, 2026-12-06; worktree 030b6117e5 for compiles, repo HEAD for orig/ and head/payload.json; no LANDING_IN_PROGRESS)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/grade_new_ns.txt; HEAD = census compiles) | 33 RELOCATION_MATCH PASS | 33 RELOCATION_MATCH PASS |
| vland strict headers + leaf (grade_head_st.txt / grade_new_st.txt) | 33 HEADER_POLICY (69 WARN) | 32 RELOCATION_MATCH PASS; 0x00848730 HEADER_POLICY, the same four SHARED_HEADER_AVAILABLE warnings as HEAD (non-regression, ruling) |
| leafcmp HEAD v new (evidence/leafcmp.txt) | - | 33/33 leaf bytes raw EQUAL, relocation offsets SAME, .drectve EQUAL; renamed relocations only: the ctor / base-ctor / vftable spellings and `""` -> `?NullChar@CCharString@@1DB` (the shared CCharString's GetPString; same retail target, already in the table) |
| pk_all --leaf=<self> --tsv (pk_head.tsv / pk_new.tsv) | 30 rows with one NEQ copy (the row-local CAnimFilterOfGroup ctor) | 31 ctor rows: 0 NEQ (7 EQ, 6 NOADDR, all leafref n / reach n); JackOfBladesFloat 0 NEQ; **0x00848730: one leaf-referenced, reachable NEQ copy `??$GetSubDef@VCCarryableDef@@@CDefClassBase@@...`, identical at HEAD** (RN-W2B-1 would hold the row: ruling) |
| class ??_G v retail vftable slot 0 (round three's OBJCHECK_relanded.txt) | - | EQ for all 32 |
| table re-derive (every (symbol, target) the new objects relocate, reloc_identity) | - | the only pairs missing from the table are the 31 namespaced vftables and the namespaced CarryingGoodsStand ctor, all added by the replace lines |
| apply_table --dry (repo tables) | - | TABLE_CHANGES 32 replace + 2 delete, HAND 1 rewitness: 0 misses, multi-target 22 -> 22 (the two deletes assume runs/basectors applied) |
| old-spelling census (evidence/census.txt) | - | no landed object outside the run binds a unit ctor |

Not run in this session: name_gate, laymove (the headers' layouts are the ones the landed sibling rows use; sizeof asserted by the
rows' tests), definer link, tracker dry run (EXPECTED_MOVES.tsv written first), witness501s.
