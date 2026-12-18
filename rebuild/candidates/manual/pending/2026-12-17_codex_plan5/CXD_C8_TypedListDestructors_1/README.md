# CXD_C8_TypedListDestructors_1

Base: 184e8cd590ffecc720fd4e347b77c04ea5ee67d0

## Scope

Group CBase_012b1ab0 has 23 split_unknown records. I propose 15 PKCTRList virtual destructor spellings. Eight records remain open. The pending check passed all 15 decisions against 35 ledger lines and the reservation check returned RESERVED_OK. No staged files, table labels or header claims.

## Evidence

Each function stores the shared CTypedListBase table 012b1ab0 and returns. The seven bytes c7 01 b0 1a 2b 01 c3 are identical at all 23 addresses. I verified these additional relationships for each address using retail Fable.exe.

1. The deleting destructor at slot 4 of the first table calls this exact function. The relative branch starts at +3.
2. An exception cleanup in the constructor for the second table also reaches this exact function by a relative branch at +3.
3. The two tables have identical function addresses in slots 0 through 3 and 5 through 16. Both use the same typed traversal or transfer path. Slot 4 differs as expected for the two destruction levels.
4. DECISIONS.tsv gives the individual item witnesses. I used the typed visitor or transfer spelling already established in the corresponding list work and checked the parent use separately. libpk/PKCTRList.h, the landed 00c2cd90 event destructor and the 00c2dfc0 segment deleting destructor establish the virtual base-destructor spelling.

| Destructor | Slot 4 | Constructor cleanup | First table | Second table | Typed method | Item |
|---|---|---|---|---|---|---|
| 00c0f040 | 00c0fd50 | 012112a0 | 012b2488 | 012b2350 | 00c0f6e0 | CDriver |
| 00c0f050 | 00c0fd90 | 012112c0 | 012b24d0 | 012b23a0 | 00c0f7d0 | CQueuedEvent |
| 00c0f060 | 00c0fdd0 | 012112e0 | 012b2518 | 012b23f0 | 00c0f9d0 | CDriverGroup |
| 00c2b170 | 00c2b810 | 01213730 | 012b4340 | 012b4460 | 00c2b180 | CGridCursor |
| 00c2f970 | 00c2fff0 | 01213e30 | 012b4a70 | 012b4b48 | 00c2fee0 | SSampleHeader |
| 00c2fbc0 | 00c30140 | 01213e50 | 012b4ab8 | 012b4b90 | 00c30030 | SDriverRecord |
| 00c2fe10 | 00c30290 | 01213e70 | 012b4b00 | 012b4bd8 | 00c2fe20 | CEventRecord |
| 00c30bd0 | 00c30db0 | 01213ff0 | 012b4c78 | 012b4cc0 | 00c30be0 | CLoadMessage |
| 00c368b0 | 00c36a90 | 012144d0 | 012b5138 | 012b5180 | 00c36980 | CAmbientEmitter |
| 00c38060 | 00c38240 | 01214710 | 012b52e0 | 012b5328 | 00c38130 | CAmbientSource |
| 00c3ade0 | 00c3afd0 | 01214d30 | 012b5530 | 012b5578 | 00c3adf0 | SDriverIndexNode |
| 00c3b370 | 00c3b560 | 01214dc0 | 012b5608 | 012b5650 | 00c3b380 | SSampleIndexNode |
| 00c45210 | 00c45400 | 01215460 | 012b7c10 | 012b7ca0 | 00c452f0 | CAmbientEvent |
| 00c47820 | 00c47ab0 | 01215750 | 012b7ef8 | 012b7f88 | 00c479a0 | CAmbientTrigger |
| 00c478d0 | 00c47cf0 | 01215790 | 012b7f40 | 012b7fd0 | 00c47af0 | CAmbientChannel |

## Application boundary

The old T destructor spelling occurs at 175 addresses including a B pilot, lane C and parked rows. Coordinate the full old-spelling set. Preserve each constructor cleanup, the slot 4 deleting destructor and the separate embedded container destructor. Apply through the shared template and verify each emitted copy.

The resource, sound and emitter lists have repeated item types across different table pairs. The seven affected addresses would collapse to three template names. LEFT.tsv records every collision and the unnamed host +38h list. No fallback type was invented to distinguish them.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 00c0f4d0  CXD_D8_HostLists_1 (proposal only).
