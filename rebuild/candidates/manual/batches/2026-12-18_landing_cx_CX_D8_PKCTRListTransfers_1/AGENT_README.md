# CX_D8_PKCTRListTransfers_1

Base: bd6ff1a9d20d3313e2ebea8b65dcb2f5eeb143ea

## Scope and evidence

This libpk module kit covers eight PKCTRList transfers and twelve comparison methods. All names are descriptive. The executable contains the source path for PKCTRList.h at 012b1d14. I checked all 38 table entries listed below against the retail executable. Each transfer calls the source count, the destination implementation count and reserve, then GetFirst, Remove, Add and GetFirst. The comparison methods form the first four slots on the grid, segment and event record lists.

| Address | Name | Evidence |
| --- | --- | --- |
| 00c0f5d0 | `CDriverList::TransferAllFrom` | Slot 16 at 012b2350 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CScriptHost.h places this driver list at +0x50. Construction at 00c0edf0 and removal at 00c0eaf0 agree with CDriver slot 11 at 00c0f220. |
| 00c2b6c0 | `CGridCursorList::TransferAllFrom` | Slot 16 at 012b4340 and 012b4460 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780. |
| 00c2b750 | `CGridCursorComparator::Equal` | Slot 0 at 012b4340 and 012b4460 tests two values for equality. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780. |
| 00c2b780 | `CGridCursorComparator::Less` | Slot 1 at 012b4340 and 012b4460 tests strict ordering of two values. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780. |
| 00c2b7b0 | `CGridCursorComparator::EqualToKey` | Slot 2 at 012b4340 and 012b4460 tests a probe for equality with a value. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780. |
| 00c2b7e0 | `CGridCursorComparator::LessThanKey` | Slot 3 at 012b4340 and 012b4460 tests strict ordering of a probe against a value. Constructor 00c2a8c0 installs 012b4460 at +8. The visitor 012b4178 calls CGridCursor::Update through 00c2a470. CGridCursor.h gives CellSize at +4, read by 00c2b780. |
| 00c2cdc0 | `CEventContainer::TransferAllFrom` | Slot 16 at 012b4670 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CEventScript.h models this event list at +8. The constructor at 00c2cbd0 initializes its tree and 00c2cd90 destroys the typed base. |
| 00c2deb0 | `CSegmentList::TransferAllFrom` | Slot 16 at 012b4788 and 012b47d0 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field. |
| 00c2df40 | `CSegmentNameComparator::Equal` | Slot 0 at 012b4788 and 012b47d0 tests two values for equality. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field. |
| 00c2df60 | `CSegmentNameComparator::Less` | Slot 1 at 012b4788 and 012b47d0 tests strict ordering of two values. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field. |
| 00c2df80 | `CSegmentNameComparator::EqualToKey` | Slot 2 at 012b4788 and 012b47d0 tests a probe for equality with a value. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field. |
| 00c2dfa0 | `CSegmentNameComparator::LessThanKey` | Slot 3 at 012b4788 and 012b47d0 tests strict ordering of a probe against a value. CSegmentFile.h places Name at +8 in the 12-byte segment allocated by 00c2da20. Slot comparisons call CString::Compare at 00c0bce0 on that field. |
| 00c30180 | `CBankRecordList<CEventRecord>::TransferAllFrom` | Slot 16 at 012b4b00 and 012b4bd8 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0. |
| 00c30210 | `CEventCriteriaComparator::EqualValue` | Slot 0 at 012b4b00 and 012b4bd8 tests two values for equality. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0. |
| 00c30230 | `CEventCriteriaComparator::LessValue` | Slot 1 at 012b4b00 and 012b4bd8 tests strict ordering of two values. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0. |
| 00c30250 | `CEventCriteriaComparator::EqualKey` | Slot 2 at 012b4b00 and 012b4bd8 tests a probe for equality with a value. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0. |
| 00c30270 | `CEventCriteriaComparator::LessKey` | Slot 3 at 012b4b00 and 012b4bd8 tests strict ordering of a probe against a value. CBankData at 00c2eed0 builds the CBankRecordList<CEventRecord> in CBankProcessor.h at +0x20 through 00c306d0, which installs 012b4bd8. AddEvent 00c2e8d0 reads its leading criteria CString, compared through 00c0bce0. |
| 00c30ca0 | `CLoadLog::TransferAllFrom` | Slot 16 at 012b4c78 and 012b4cc0 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CScriptHost.h models this log with validity at +0x30. Constructor 00c308f0 installs the table and 00c307e0 inserts a message with text at +4 and sequence at +8. |
| 00c3aeb0 | `CDriverIndexList::TransferAllFrom` | Slot 16 at 012b5530 and 012b5578 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CBankProcessor 00c2e0c0 constructs the driver map at +0x0c through 00c3abf0. The driver comparator uses getter 00c3ab20 for the index at +4 of a pointer and index pair. |
| 00c3b440 | `CSampleIndexMap::TransferAllFrom` | Slot 16 at 012b5608 and 012b5650 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CBankProcessor.h models the map at +0x3c built by 00c3b180. Add at 00c3b0e0 inserts the sample pointer and index constructed by 00c3b0c0. |

## Ownership and headers

The 20 physical rows belong to 11 CODEX units. I searched the full compiled source and test trees for the previous owner and parameter names. The only hits were these 20 sources and 12 matching behavior tests. The pending check passed all 20 decisions and the reservation check returned RESERVED_OK. Unlisted rows: none. Shared rows: none. Header claims: none.

The transfer at 00c30180 uses CBankRecordList<CEventRecord> from CBankProcessor.h. The grid comparisons include CGridCursor.h. The segment transfer uses CSegmentFile.h. That header puts CSegment::Name at +8, where the comparison methods load the CString. The eight segment and event comparisons keep the same local CString declarations as HEAD because engine/CString.h lacks Compare. The segment comparisons use a forward declaration and read the name at the verified offset. HDR_AS_HEAD.txt lists the eight existing warnings.

## Automatic tracker change

The tracker also changes 012b47d0 from agree_unverified to agree_descriptive. The vtable keeps its sole spelling ??_7CSegmentList@@6B@ and witness 00c2da20. Only the status and vft_basis fields change when the descriptive method at 00c2deb0 identifies CSegmentList. This address occurs in EXPECTED_MOVES.tsv as a tracker result. It has no ownership, name, source, relocation or label edit.


## Checks

The stock landing gate ended in `KIT_CX_D8_PKCTRLISTTRANSFERS_1_GATES_PASS` on the base above.

- All 20 naming decisions passed the pending ledger and reservation checks. All 20 owners passed behavior tests, with 12 MATCH and 8 RELOCATION_MATCH grades. Every row used strict leaf grading. 12 rows used strict headers and 8 retained the header policy at HEAD.
- The gate verified 16 whole objects under the rename map and 4 leaf comparisons. PROOF.tsv records the per-row results.
- The include, assembly policy and placeholder checks passed. No new header warning appeared. No header changed, so header equivalence was unnecessary.
- The pick-any census recorded 0 equal copies, 16 entries without mapped addresses and zero gained differing copies. No owner object defined a vtable. The before and after vtable reports were identical.
- The residual binder and orphan checks passed. The gate found no strong-definition clash or new duplicate at link time. The relocation table has no changes and no new multi-target symbol.
- The tracker reproduced all 21 expected changes, 1 from agree_unverified to agree_descriptive, 20 from standin to agree_descriptive. No record entered a split status.

The four CSegmentNameComparator objects also emit a separate SegmentName accessor. Each retail leaf passes byte and relocation checks. The accessor copies are unreachable from the leaves, and the gate lists them as unbooked and unreached.

LEFT: none.

## Landing

Queue subject: `land: Name libpk list transfers and comparators (Codex kit CX_D8_PKCTRListTransfers_1)`

Body: Name eight transfer methods and the twelve comparison methods for cursors, segments and event records. The tracker also recognizes the existing CSegmentList vtable as descriptive. All 20 rows pass the landing gate. The kit leaves shared headers and relocation bindings unchanged.
