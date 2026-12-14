> Superseded for the grouped builds. See [the final inventory verification](../../owner-checks/inventory/README.md) for the checked replacement and exclusion list. The original standalone-owner findings below remain valid when those changes are omitted.

# 005f59c7 CTCInventoryAbilities::ConstructPCExpressionsList

The packet records no_test as the first hold. Write a self-contained behaviour test (C++03, /Od /W3, no /EHsc, include/ only) that links the row object, with a case for every condition in the row and fixtures for its callees.

| Check | Evidence |
| --- | --- |
| source bytes | 2652 |
| native extent | 2652 |
| nonrelocation differences | 0 |
| coff fields | 169 |
| stock counted fields | 148 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | PRIOR_RECEIPT=4,PROVEN_TU_STATIC=1,STRING=21,TREE=143 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 005f59c7_TEST PASS 8192 expression menu cases |
| fixture existing names | 35 |
| fixture registry only | 17 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 1 |
| all matching body split fields | 6 |
| family adjusted split fields | 4 |
| all assigned adjusted split fields | 0 |
| vtables | 3 tables, 3 slots, 0 findings |
| stock errors | 0 |
| stock warnings | 0 |
| related units | 1 |
| preexisting matched copy split fields | 1 |
| full verification | HELD |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/005f59c7/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

The preexisting copy field is independently reproduced in compatibility/stock-crt/INCUMBENT_CRT_CALL.tsv. The adjusted columns count new post-family differences. The raw split column retains the incumbent mismatch.

## Selected production bodies and remaining owners

Held. The independent 005ee3b3, 005f1526 and 005f45b5 definitions still conflict with the exact primary. Each order passes 8,192 expression menu cases. The linked image checks cover 33 production functions, 408 fields and 14 virtual slots. See the [physical group](compatibility/EXPRESSIONS_VERIFICATION.md) and [selection report](compatibility/owned-paths63/stream/all-slots/VERIFICATION.json).

## Production stream and compressor tables

The [updated group](compatibility/owned-paths63/stream-slots/all-slots/VERIFICATION.json) passes both orders with 55 production bodies, 443 fields and 22 virtual slots per order. All checked slots select production code. The nine earlier loader fixtures are replaced. The [stream owner notes](../00589402/compatibility/owned-paths63/stream-owners/README.md) identify the corrected names and the controlled codec boundary. The [external services](compatibility/owned-paths63/stream-slots/all-slots/EXTERNAL.tsv) record 54 fixture services per order. Separate sibling ownership still needs the coordinated decision documented in [the inventory review](../../owner-checks/inventory/SIBLINGS.tsv).
