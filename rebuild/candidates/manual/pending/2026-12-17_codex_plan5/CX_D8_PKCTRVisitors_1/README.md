# CX_D8_PKCTRVisitors_1

Base: e7ff7e12515cc3c2d1c8d6a3baaa90560b834d44

## Scope and evidence

This libpk PKCTRList kit names 23 visitor methods, seven list transfers and one source comparison. The retail path at 012b1d14 identifies PKCTRList.h. Each function below was checked against its stated retail table slot. Each visitor also uses the stack adapter identified in its own function. All 31 names are descriptive.

| Address | Name | Evidence |
| --- | --- | --- |
| 00c0a0a0 | `PKCTRList<CListItem>::ForEach` | Slot 10 at 012b1bc0 and 012b1b78 passes stack visitor 012b1c88 to slot 13 of the implementation at +4. RunAllItems 00c10400 creates the list with this typed prefix. Its first comparator at 00c09d20 compares CListItem keys through the secondary getter. |
| 00c0a1b0 | `CSoundSystemList::TransferAllFrom` | Slot 16 at 012b1c98 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b1c00. CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CScriptHost to its owner at +4 through slot 9. |
| 00c0a3b0 | `PKCTRList<CScriptHost>::ForEach` | Slot 10 at 012b1c00 and 012b1c98 wraps the typed visitor and passes it to implementation slot 13. CSoundSystem 00c094a0 installs the registry at +4. The bank constructor 00c0edf0 adds this CScriptHost to its owner at +4 through slot 9. |
| 00c0f6e0 | `PKCTRList<CDriver>::ForEach` | Slot 10 at 012b2288 and 012b2350 passes stack visitor 012b2398 to slot 13 of the implementation at +4. CScriptHost.h types the +0x50 list. Constructor 00c0edf0 installs its table and 00c0eaf0 drains drivers through GetFirst. |
| 00c0f7d0 | `CEventList::TransferAllFrom` | Slot 16 at 012b23a0 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b22c8. CScriptHost 00c0edf0 installs this list at +0x60. QueueEvent 00c0e9e0 adds 12-byte CQueuedEvent records, and GetQueuedEvent 00c0e6b0 retrieves one by type. |
| 00c0f8e0 | `PKCTRList<CQueuedEvent>::ForEach` | Slot 10 at 012b22c8 and 012b23a0 wraps the typed visitor and passes it to implementation slot 13. CScriptHost 00c0edf0 installs this list at +0x60. QueueEvent 00c0e9e0 adds 12-byte CQueuedEvent records, and GetQueuedEvent 00c0e6b0 retrieves one by type. |
| 00c0f9d0 | `CGroupRegistry::TransferAllFrom` | Slot 16 at 012b23f0 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b2308. CScriptHost 00c0edf0 installs this registry at +0x74. FindGroup 00c0e950 queries by number and CreateGroup 00c0e8e0 creates a CDriverGroup through 00c1e6d0. |
| 00c0fae0 | `PKCTRList<CDriverGroup>::ForEach` | Slot 10 at 012b2308 and 012b23f0 wraps the typed visitor and passes it to implementation slot 13. CScriptHost 00c0edf0 installs this registry at +0x74. FindGroup 00c0e950 queries by number and CreateGroup 00c0e8e0 creates a CDriverGroup through 00c1e6d0. |
| 00c153a0 | `PKCTRList<CEvent>::ForEach` | Slot 10 at 012b2848 and 012b4670 passes stack visitor 012b28c8 to slot 13 of the implementation at +4. CEventScript.h types the +8 event container. 00c2cbd0 builds it, 00c2d030 destroys it and 00c2cd90 is its typed base destructor. |
| 00c15450 | `PKCTRList<CEventScript>::ForEach` | Slot 10 at 012b2888 and 012b29b0 passes stack visitor 012b28d0 to slot 13 of the implementation at +4. PKCDeferredBank 00c14f90 places this registry at +0x10. 00c2cbd0 inserts the script there through slot 9, as CEventScript.h models. |
| 00c24320 | `PKCTRList<CPooledResource>::ForEach` | Slot 10 at 012b3938 and 012b3ec8 passes stack visitor 012b3aac to slot 13 of the implementation at +4. CSoundEventSet constructs this list at 00c222d0. Activate 00c26560 inserts a CPooledResource, indexed by GetIndexSlot 00c26740. |
| 00c243d0 | `PKCTRList<CSoundControl>::ForEach` | Slot 10 at 012b3978 and 012b3f10 passes stack visitor 012b3ab4 to slot 13 of the implementation at +4. CSoundEventSet.h places this table at +0xd8. CSoundEvent 00c21c20 and CSoundEventGroup 00c29f70 both use that index. CSoundControl describes their shared slot getter. |
| 00c24b40 | `PKCTRList<CStreamBuffer>::ForEach` | Slot 10 at 012b3a38 and 012b38f0 passes stack visitor 012b3bf0 to slot 13 of the implementation at +4. CStreamBuffer::Attach 00c262e0 adds the buffer to CSoundEventSet::LoadingBuffers at +0x2e8. ApplyFilter 00c22260 visits this list through slot 10. |
| 00c2b030 | `PKCTRList<CSoundResource>::ForEach` | Slot 10 at 012b4190 and 012b7ce8 passes stack visitor 012b4250 to slot 13 of the implementation at +4. CAmbientEmitter 00c44eb0 installs the table at +0x50. AcquireSounds 00c44ce0 adds CSoundResource pointers from the bank. |
| 00c2b0d0 | `PKCTRList<CResourceEntry>::ForEach` | Slot 10 at 012b41d0 and 012b51f0 passes stack visitor 012b4258 to slot 13 of the implementation at +4. CResourceMap 00c372c0 owns this list at +0x10. Entry construction 00c364a0 registers the entry, and ReleaseEntry 00c2a5c0 checks the surviving count. |
| 00c2b180 | `PKCTRList<CGridCursor>::ForEach` | Slot 10 of 012b4210, 012b4340 and 012b4460. Constructor 00c2a8c0 installs the list at +8. SendState 00c2a7a0 dispatches through +8 with 012b4178. Its adapter 00c2a470 takes CGridCursor* and binds CGridCursor::Update at 00c371c0. CGridCursor.h gives the struct type and float key at +4. |
| 00c2c0d0 | `PKCTRList<CSoundEmitter>::ForEach` | Slot 10 at 012b44c8 and 012b4510 wraps the typed visitor and passes it to implementation slot 13. Constructor 00c2bd90 builds this two-word index at +0x34. The emitter 00c37c90 registers here, and the 00c2c250 comparator reads the key at emitter +8 constructed at 00c38330. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive. |
| 00c2c1c0 | `CEmitterKeyIndex::TransferAllFrom` | Slot 16 at 012b4510 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b44c8. Constructor 00c2bd90 builds this two-word index at +0x34. The emitter 00c37c90 registers here, and the 00c2c250 comparator reads the key at emitter +8 constructed at 00c38330. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive. |
| 00c2c310 | `CEmitterSourceIndex::TransferAllFrom` | Slot 16 at 012b4558 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b44c8. Constructor 00c2bd90 builds this source index at +4, final table 012b45e8. The emitter 00c37c90 registers here. CreateEntriesForSource 00c37c40 uses its +8 source pointer. The class key follows all five siblings 00c2c050 through 00c2c090 at 012b44c8, 012b4510 and 012b4558. The type name is descriptive. |
| 00c2c3c0 | `CEmitterSourceIndex::LessBySourceThenAddress` | Slot 1 at 012b4558 orders the +8 source pointer as an unsigned key and breaks ties by address. Constructor 00c2bd90 builds this source index at +4, final table 012b45e8. The emitter 00c37c90 registers here. CreateEntriesForSource 00c37c40 uses its +8 source pointer. |
| 00c2ddf0 | `PKCTRList<CSegment>::ForEach` | Slot 10 at 012b4740 and 012b47d0 passes stack visitor 012b4780 to slot 13 of the implementation at +4. CSegmentFile.h models the concrete list constructed by 00c2dfe0. Deleting destructor 00c2dfc0 calls the CSegment specialization at 00c2dde0. |
| 00c2f980 | `PKCTRList<SSampleHeader>::ForEach` | Slot 10 at 012b4998 and 012b4b48 passes stack visitor 012b4a58 to slot 13 of the implementation at +4. CBankProcessor.h types the bank at +0 as a sample header list. 00c2eed0 calls its constructor 00c304f0. That constructor and destructor 00c30550 install 012b4b48. |
| 00c2fbd0 | `PKCTRList<SDriverRecord>::ForEach` | Slot 10 at 012b49d8 and 012b4b90 passes stack visitor 012b4a60 to slot 13 of the implementation at +4. CBankProcessor.h types the driver record list at +0x10. 00c2eed0 constructs it through 00c305e0. The constructor and destructor 00c30640 install 012b4b90. |
| 00c2fe20 | `PKCTRList<CEventRecord>::ForEach` | Slot 10 at 012b4a18 and 012b4bd8 passes stack visitor 012b4a68 to slot 13 of the implementation at +4. CBankProcessor.h types the event record list at +0x20. 00c2eed0 calls 00c306d0 to build it. 00c30730 destroys it. Both use 012b4bd8. |
| 00c30be0 | `PKCTRList<CLoadMessage>::ForEach` | Slot 10 at 012b4c30 and 012b4cc0 passes stack visitor 012b4c70 to slot 13 of the implementation at +4. 00c308f0 builds the log with validity at +0x30. 00c307e0 inserts the message with string at +4 and serial at +8, and 00c30940 destroys its string. CScriptHost.h types CLoadLog. |
| 00c368c0 | `PKCTRList<CAmbientEmitter>::ForEach` | Slot 10 at 012b50f0 and 012b5138 wraps the typed visitor and passes it to implementation slot 13. Resource entry constructor 00c364a0 installs 012b5180 at +0x14. Its destructor 00c36590 releases the entries through FreeAllocation 00c36290, which queries this list and deletes a CAmbientEmitter. |
| 00c36980 | `CAllocationRegistry::TransferAllFrom` | Slot 16 at 012b5138 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b50f0. Resource entry constructor 00c364a0 installs 012b5180 at +0x14. Its destructor 00c36590 releases the entries through FreeAllocation 00c36290, which queries this list and deletes a CAmbientEmitter. |
| 00c38070 | `PKCTRList<CAmbientSource>::ForEach` | Slot 10 at 012b5298 and 012b52e0 wraps the typed visitor and passes it to implementation slot 13. Emitter constructor 00c37c90 installs 012b5328 at +0x28. CreateEntry 00c37990 creates the 0x68-byte object at 00c47340 and registers it here. The constructor starts CAmbientSource::CreateTriggers at 00c47050. |
| 00c38130 | `CAmbientSourceList::TransferAllFrom` | Slot 16 at 012b52e0 reserves the combined count and moves each item through list slots 11, 8 and 9. Slots 10 to 15 match 012b5298. Emitter constructor 00c37c90 installs 012b5328 at +0x28. CreateEntry 00c37990 creates the 0x68-byte object at 00c47340 and registers it here. The constructor starts CAmbientSource::CreateTriggers at 00c47050. |
| 00c3adf0 | `PKCTRList<SDriverIndexNode>::ForEach` | Slot 10 at 012b54e8 and 012b5578 passes stack visitor 012b5528 to slot 13 of the implementation at +4. CBankProcessor 00c2e0c0 constructs the driver map at +0x0c via 00c3abf0. CBankProcessor.h models its pointer/index pair. SDriverIndexNode follows the adjacent SSampleIndexNode spelling for the driver map. |
| 00c3b380 | `PKCTRList<SSampleIndexNode>::ForEach` | Slot 10 at 012b55c0 and 012b5650 passes stack visitor 012b5600 to slot 13 of the implementation at +4. CBankProcessor 00c2e0c0 builds the sample map at +0x3c via 00c3b180. 00c3b0e0 inserts the SSampleIndexNode constructed by 00c3b0c0, as CBankProcessor.h models. |

The grid list at 00c2b180 uses the existing CGridCursor type. The constructor at 00c372c0 registers a 0x50-byte item in its owner's +8 list. The float at +4 is CellSize. The callback at 00c2a470 calls CGridCursor::Update, as recorded in reloc_bindings.tsv. For CSoundEmitter, the class key is a consistency choice based on the list and comparator declarations at 00c2c050 and 00c2c250. The local adapter at 00c37c40 uses an address-qualified struct. The original class key is unproven.

## Ownership

These 31 physical source rows and the 23 unwind addresses are reserved for CODEX. The source rows share the existing PKCTRList model. No shared rows, path changes or new relocation bindings. Header claims: none.

Unlisted rows: the following unchanged unwind files include the corresponding parent source. Both records keep the same parent symbol and address set per PLAN5 section 0.4. OPTION_S.tsv and EH_PARENTS.tsv record each pair.

| Unwind | Parent |
| --- | --- |
| 01210cc0 | 00c0a0a0 |
| 01210d40 | 00c0a3b0 |
| 012111c0 | 00c0f6e0 |
| 01211200 | 00c0f8e0 |
| 01211240 | 00c0fae0 |
| 01211ad0 | 00c153a0 |
| 01211af0 | 00c15450 |
| 01212f90 | 00c24320 |
| 01212fb0 | 00c243d0 |
| 01213090 | 00c24b40 |
| 01213670 | 00c2b030 |
| 01213690 | 00c2b0d0 |
| 012136b0 | 00c2b180 |
| 01213870 | 00c2c0d0 |
| 01213b40 | 00c2ddf0 |
| 01213d10 | 00c2f980 |
| 01213d60 | 00c2fbd0 |
| 01213db0 | 00c2fe20 |
| 01213fd0 | 00c30be0 |
| 012144b0 | 00c368c0 |
| 012146f0 | 00c38070 |
| 01214d10 | 00c3adf0 |
| 01214da0 | 00c3b380 |

LEFT.tsv records 00c0f440. The batch tool reverted both files because the GetFirst test redeclared PKCTRList locally. A later pass should put the test on the shared header.

## Checks

All 32 original decisions passed the pending ledger and reservation checks. The retained set contains 31 names and 54 owners. The four previous pick-any refusals at 00c24320, 00c243d0, 00c24b40 and 00c2b030 now retain their existing local CParam adapters. The new symbols use the shared list template. The symbol census over 502 candidate objects found no outside definitions and seven existing references to the selected CEvent and CSegment visitor symbols.

The stock gate ran on a clean scratch copy of the stated base. The gate log ends in `KIT_CX_D8_PKCTRVISITORS_1_GATES_PASS`.

- All 54 behavior tests passed with strict headers and strict leaf checks. Eight functions graded MATCH. The 23 visitor methods and their 23 unwind records graded RELOCATION_MATCH.
- The pre-proof passed whole-object rename equality for all 54 records. The gate repeated eight whole-object checks and 46 leaf comparisons using the visitor maps in LEAFEQ.tsv. All passed.
- Header policy found zero new warnings on 31 source files. No header was edited, so no header equivalence check was needed. The placeholder and include checks passed.
- The pick-any check reported 161 entries without a mapped address, zero differing copies and no newly gained copies without a home. The gate found zero residual binders and no outside definitions of the 31 new symbols. No strong-definition clash or new multi-target binding appeared.
- All 46 objects with a vtable kept their HEAD verdict. The checker still cannot locate the 23 local CParam adapter vtables in retail by symbol. Each adapter occurs once in the parent and once in its unwind object. The full pre-proof reports were identical and the gate accepted all 46 unchanged verdicts without VT_ACCEPT entries.
- The new owner link returned 0 with no LNK2005 or LNK1169 messages. The HEAD control returned 145 with 24 duplicate-definition or linker failure lines from the parent and unwind objects. The gate found no new duplicate.
- The tracker reproduced exactly 54 moves. Thirty-one stand-ins became agree_descriptive and 23 became agree_std. No split or spelling gain outside EXPECTED_MOVES.tsv occurred. All 54 addresses retain their existing ownership.

## Landing

Queue subject: `land: Name libpk list visitors, transfers and emitter ordering (Codex kit CX_D8_PKCTRVisitors_1)`

Body: Name 23 PKCTRList visitors, seven list transfers and one emitter comparison. Preserve each visitor adapter and update its unwind record with the same parent symbol. All 54 records pass strict grading and behavior tests, producing 31 descriptive agreements and 23 standard agreements. The kit leaves headers and relocation bindings unchanged.
