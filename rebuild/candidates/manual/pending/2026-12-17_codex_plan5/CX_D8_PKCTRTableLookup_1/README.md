# CX_D8_PKCTRTableLookup_1

Base: 58fd44347beceafa1616e73466253dba8905a429

## Scope and evidence

The retail slot values identify four container operations and twelve table operations. The public signatures follow libpk/PKCTRList.h and the CItemTable declarations in the landed Validate and Find rows at 00c348f0 and 00c34930. The pointer array operations at 00c1e640 and 00c1e900 keep their existing CBlendEntry binding. All sixteen names are descriptive. Five unwind records retain their parent symbols.

| Address | Name | Basis | Evidence |
| --- | --- | --- | --- |
| 00c191b0 | `PKCTRRedblackTree::MorphToArray` | `string:0x012B2E98 ".\PKCTRRedblackTree.cpp"` | Slot 2 at 012b2f0c. Reports the unsupported array conversion at PKCTRRedblackTree.cpp line 18. Slot 3 is the tree no-op at 00c18a60. PKCTRRedblackTree.h declares this conversion in slot 2. The signature follows the slot in libpk/PKCTRList.h. |
| 00c324f0 | `PKCTRArray::GetItemByIndex` | `string:0x012B4E4C ".\PKCTRArray.cpp"` | Slot 9 at 012b4e80. Checks the index against the count at +0xc and diagnoses a null element at source line 190. The PKCTRList.h implementation slot map and the PKCTRArray.cpp diagnostic identify this operation. The signature follows the slot in libpk/PKCTRList.h. |
| 00c327b0 | `PKCTRArray::ForEach` | `string:0x012B4E4C ".\PKCTRArray.cpp"` | Slot 13 at 012b4e80. Passes each slot address to the visitor, diagnosing null elements at source line 220. The PKCTRList.h implementation slot map and the PKCTRArray.cpp diagnostic identify this operation. The signature follows the slot in libpk/PKCTRList.h. |
| 00c328b0 | `PKCTRArray::MorphToTree` | `string:0x012B4E4C ".\PKCTRArray.cpp"` | Slot 3 at 012b4e80. Reports the unsupported tree conversion at source line 24. The paired slot 2 is the array no-op at 00c32150. The PKCTRList.h implementation slot map and the PKCTRArray.cpp diagnostic identify this operation. The signature follows the slot in libpk/PKCTRList.h. |
| 00c34b60 | `CEntryList::GetAt` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b4fec slot 6` | Slot 6 at 012b4fec. Uses the row index to read the pointer block at +4, ignoring the column because each row has one entry. 00c34b30 constructs the list and 00c34b80 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c34b70 | `CEntryList::GetByIndex` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b4fec slot 7` | Slot 7 at 012b4fec. Indexes that same block by one argument, omitting the redundant column. 00c34b30 constructs the list and 00c34b80 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c34c40 | `CEntryList::Insert` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b4fec slot 3` | Slot 3 at 012b4fec. Appends a table entry when the requested index reaches or exceeds the count, otherwise returning -1. 00c34b30 constructs the list and 00c34b80 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. The shared CPtrArray operations remain bound with the existing CBlendEntry spelling. |
| 00c34c80 | `CEntryList::Remove` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b4fec slot 8` | Slot 8 at 012b4fec. Reads the indexed entry and calls CPtrArray::Remove at 00c1e900 on the value. 00c34b30 constructs the list and 00c34b80 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. The shared CPtrArray operations remain bound with the existing CBlendEntry spelling. |
| 00c34df0 | `CRowTable::GetColumnCount` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b501c slot 4` | Slot 4 at 012b501c. Calls the inner count accessor at 00c42ac0 after selecting a row. 00c34dd0 constructs the grid and 00c34e60 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c34e20 | `CRowTable::GetAt` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b501c slot 6` | Slot 6 at 012b501c. Indexes the row at +4, then reads the selected column through 00c42ab0. 00c34dd0 constructs the grid and 00c34e60 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c34e40 | `CRowTable::GetByIndex` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b501c slot 7` | Slot 7 at 012b501c. Selects a row, then calls the shuffle picker at 00c42a70, which avoids repeating the previous value when possible. 00c34dd0 constructs the grid and 00c34e60 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c34f30 | `CRowTable::Insert` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b501c slot 3` | Slot 3 at 012b501c. Appends to the selected row or constructs a new 12-byte row through 00c42a60. 00c34dd0 constructs the grid and 00c34e60 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c34ff0 | `CRowTable::Remove` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b501c slot 8` | Slot 8 at 012b501c. Removes one entry through 00c42b80 then deletes a row whose count fell to zero. 00c34dd0 constructs the grid and 00c34e60 destroys it. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c350f0 | `CSingleItemTable::Insert` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b504c slot 3` | Slot 3 at 012b504c. Only row zero is valid. The operation refuses a second entry with -1. Constructor 00c35170 initializes the single entry at +4 to null. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c35120 | `CSingleItemTable::GetColumnCount` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b504c slot 4` | Slot 4 at 012b504c. The column count is one when the sole pointer is present, zero otherwise. Constructor 00c35170 initializes the single entry at +4 to null. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |
| 00c35160 | `CSingleItemTable::Remove` | `one-source:libpk CItemTable::Validate 00c348f0, table 012b504c slot 8` | Slot 8 at 012b504c. Clears the sole entry at +4, ignoring both indexes. Constructor 00c35170 initializes the single entry at +4 to null. CItemTable::Validate and Find at slots 9 and 10 declare the public slot signature. |

| Unwind | Parent |
| --- | --- |
| 0121209a | 00c191b0 |
| 012141fa | 00c324f0 |
| 01214230 | 00c327b0 |
| 01214242 | 00c328b0 |
| 0121439d | 00c34f30 |

## Ownership and headers

The shared rows are 00c191b0, 00c324f0, 00c327b0, 00c328b0, 00c34e20 and 00c34e40. Pending kit file and owner lists, the decision ledger and the last twenty commits show no competing claim. Header claims: none. Unlisted rows: none.

The old identifiers also occur in comments at 00c388a0 and 00c42b80. Neither row uses them as a compiled name. The four diagnostics retain the existing local CString declarations for the stream operators and shared buffer access. HDR_AS_HEAD.txt records their existing header policy.

## Checks

The stock landing gate ended in `KIT_CX_D8_PKCTRTABLELOOKUP_1_GATES_PASS` on the base above.

- All 16 naming decisions passed the pending ledger and reservation checks. All 21 owners passed behavior tests, with 5 MATCH and 16 RELOCATION_MATCH grades. Every row used strict leaf grading. 17 rows used strict headers and 4 retained the header policy at HEAD.
- The gate verified 13 whole objects under the rename map and 8 leaf comparisons. PROOF.tsv records the per-row results.
- The include, assembly policy and placeholder checks passed. No new header warning appeared. No header changed, so header equivalence was unnecessary.
- The pick-any census recorded 5 equal copies, 29 entries without mapped addresses and zero gained differing copies. No owner object defined a vtable. The before and after vtable reports were identical.
- The residual binder and orphan checks passed. The gate found no strong-definition clash or new duplicate at link time. The relocation table has no changes and no new multi-target symbol.
- The tracker reproduced all 21 expected changes, 16 from standin to agree_descriptive, 5 from standin to agree_std. No record entered a split status.

Two outside source comments matched the text scan. Separate catalog census results under logs confirm that 00c388a0 and 00c42b80 bind neither old symbol. The Insert wording in 0121439d and its test changed with the parent.

LEFT: none.

## Landing

Queue subject: `land: Name libpk container and table operations (Codex kit CX_D8_PKCTRTableLookup_1)`

Body: Name four container methods and twelve operations on the entry list, row table and single-item table. Apply the parent symbols to their five unwind records. All 21 rows pass the landing gate. The kit leaves shared headers and relocation bindings unchanged.
