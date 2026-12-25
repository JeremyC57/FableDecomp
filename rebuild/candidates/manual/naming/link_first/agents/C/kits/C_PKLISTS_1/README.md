# C_PKLISTS_1: the functions in the slots of the audio library's list tables get their names

Account C link-first kit, 135 rows. 132 are edited. The other 3 are unwind rows that include an edited file (0x01212EA0, 0x01212EC0, 0x01213050); only their first comment line changes, it names the parent function by its new name. It lands before C_PKTABLES_2: that kit writes the 13 class tables whole, and this one names the functions that stand in them. No row of this kit writes one of these tables.

## Why

The audio library (libpk) has a family of typed lists: a list class with its key type derives from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, which derive from `PKCTRList`. A keyed or multi-keyed list table has 18 slots, an unkeyed one 17: it has no `FindByKey`. At HEAD the functions in the slots have stand-in names, each invented for its own address, so a class table written by the compiler could not match them. With the names of this kit every slot has the function that the compiler names there.

## Where each function stands

`slot:function`. A star marks a function that C_PKTABLES_2 lands (the deleting destructor, slot 4). A minus marks one that neither kit edits; it has its name at HEAD.

| List class | Table | Slots |
|---|---|---|
| CIdleBufferList | 0x012B3860 | 0:0x00C230A0 1:0x00C230C0 2:0x00C230E0 3:0x00C23100 4:0x00C234D0* 5:0x00C22F40 6:0x00C22F50 7:0x00C22F60 8:0x00C22F80 9:0x00C22FA0 10:0x00C24B40- 11:0x00C22FC0 12:0x00C22FD0 13:0x00C22FE0 14:0x00C22FF0 15:0x00C23000 16:0x00C23010 17:0x00C23080 |
| CBusyBufferList | 0x012B38A8 | 0:0x00C23200 1:0x00C23220 2:0x00C23240 3:0x00C23260 4:0x00C234F0* 5:0x00C22F40 6:0x00C22F50 7:0x00C22F60 8:0x00C22F80 9:0x00C22FA0 10:0x00C24B40- 11:0x00C22FC0 12:0x00C22FD0 13:0x00C22FE0 14:0x00C22FF0 15:0x00C23000 16:0x00C23170 17:0x00C231E0 |
| CLoadingBufferList | 0x012B38F0 | 0:0x00C23340 1:0x00C23360 2:0x00C23370 3:0x00C23420 4:0x00C23510* 5:0x00C22F40 6:0x00C22F50 7:0x00C22F60 8:0x00C22F80 9:0x00C22FA0 10:0x00C24B40- 11:0x00C22FC0 12:0x00C22FD0 13:0x00C22FE0 14:0x00C22FF0 15:0x00C23000 16:0x00C232D0 |
| CEventPriorityList | 0x012B3AC8 | 0:0x00C24600 1:0x00C24620 2:0x00C24640 3:0x00C24660 4:0x00C24BE0* 5:0x00C23770 6:0x00C23780 7:0x00C23790 8:0x00C237B0- 9:0x00C237D0 10:0x00C24480- 11:0x00C237F0 12:0x00C23800 13:0x00C23810 14:0x00C23820 15:0x00C23830 16:0x00C24570 17:0x00C245E0 |
| CListeningEventList | 0x012B3B10 | 0:0x00C24760 1:0x00C24780 2:0x00C247A0 3:0x00C247C0 4:0x00C24C00* 5:0x00C23770 6:0x00C23780 7:0x00C23790 8:0x00C237B0- 9:0x00C237D0 10:0x00C24480- 11:0x00C237F0 12:0x00C23800 13:0x00C23810 14:0x00C23820 15:0x00C23830 16:0x00C246D0 17:0x00C24740 |
| CPlaybackPriorityList | 0x012B3B58 | 0:0x00C248C0 1:0x00C248E0 2:0x00C24900 3:0x00C24920 4:0x00C24C20* 5:0x00C23880 6:0x00C23890 7:0x00C238A0 8:0x00C238C0 9:0x00C238E0 10:0x00C24940 11:0x00C23900 12:0x00C23910 13:0x00C23920 14:0x00C23930 15:0x00C23940 16:0x00C24830 17:0x00C248A0 |
| CCachedBufferList | 0x012B3BA8 | 0:0x00C24AC0 1:0x00C24AE0 2:0x00C24B00 3:0x00C24B20 4:0x00C24C40* 5:0x00C22F40 6:0x00C22F50 7:0x00C22F60 8:0x00C22F80 9:0x00C22FA0 10:0x00C24B40- 11:0x00C22FC0 12:0x00C22FD0 13:0x00C22FE0 14:0x00C22FF0 15:0x00C23000 16:0x00C24A30 17:0x00C24AA0 |
| CPooledResourceList | 0x012B3EC8 | 0:0x00C24D10 1:0x00C24D40 2:0x00C24D60 3:0x00C24D80 4:0x00C25640* 5:0x00C23550 6:0x00C23560 7:0x00C23570 8:0x00C23590- 9:0x00C235B0 10:0x00C24320- 11:0x00C235D0 12:0x00C235E0 13:0x00C235F0 14:0x00C23600 15:0x00C23610 16:0x00C24C80 17:0x00C24CF0 |
| CSoundControlList | 0x012B3F10 | 0:0x00C24E70 1:0x00C24EA0 2:0x00C24EC0 3:0x00C24EE0 4:0x00C25660* 5:0x00C23660 6:0x00C23670 7:0x00C23680 8:0x00C236A0- 9:0x00C236C0 10:0x00C243D0- 11:0x00C236E0 12:0x00C236F0 13:0x00C23700 14:0x00C23710 15:0x00C23720 16:0x00C24DE0 17:0x00C24E50 |
| CEventSampleList | 0x012B3F58 | 0:0x00C24FD0 1:0x00C24FF0 2:0x00C25010 3:0x00C25030 4:0x00C25680* 5:0x00C23770 6:0x00C23780 7:0x00C23790 8:0x00C237B0- 9:0x00C237D0 10:0x00C24480- 11:0x00C237F0 12:0x00C23800 13:0x00C23810 14:0x00C23820 15:0x00C23830 16:0x00C24F40 17:0x00C24FB0 |
| CDriverRecordList | 0x012B4B90 | 0:0x00C300C0 1:0x00C300E0 2:0x00C30100 3:0x00C30120 4:0x00C303C0* 5:0x00C2F5D0- 6:0x00C2F5E0- 7:0x00C2F5F0- 8:0x00C2F610- 9:0x00C2F630- 10:0x00C2FBD0- 11:0x00C2F650- 12:0x00C2F660- 13:0x00C2F670- 14:0x00C2F680- 15:0x00C2F690- 16:0x00C30030 17:0x00C300A0 |
| CEventRecordList | 0x012B4BD8 | 0:0x00C30210 1:0x00C30230 2:0x00C30250 3:0x00C30270 4:0x00C303E0* 5:0x00C2F6E0- 6:0x00C2F6F0- 7:0x00C2F700- 8:0x00C2F720- 9:0x00C2F740- 10:0x00C2FE20- 11:0x00C2F760- 12:0x00C2F770- 13:0x00C2F780- 14:0x00C2F790- 15:0x00C2F7A0- 16:0x00C30180 17:0x00C301F0 |
| CSampleIndexList | 0x012B5650 | 0:0x00C3B4D0 1:0x00C3B500 2:0x00C3B520 3:0x00C3B540 4:0x00C3B620* 5:0x00C3B280- 6:0x00C3B290- 7:0x00C3B2A0- 8:0x00C3B2C0- 9:0x00C3B2E0- 10:0x00C3B380- 11:0x00C3B300- 12:0x00C3B310- 13:0x00C3B320- 14:0x00C3B330- 15:0x00C3B340- 16:0x00C3B440 17:0x00C3B4B0 |

Rows of the kit that stand in none of these tables:

- 0x00C25C60, 0x00C25CE0 and 0x00C25D50: `GetSample` and the two comparison operators of CSampleRef. The operators are called from the comparison functions 0x00C24760, 0x00C247A0 (`==`) and 0x00C24780, 0x00C247C0 (`<`) of a list table.
- 0x00C3B0B0: `GetKey` of SSampleIndexNode. Its file also holds the four comparison functions 0x00C3B4D0, 0x00C3B500, 0x00C3B520 and 0x00C3B540, which are thin rows of it.
- 0x00C24990, 0x00C249A0 and 0x00C249C0: destructor and slots 0 and 1 of the adapter table 0x012B3BA0, which `ForEach` 0x00C24940 stores. The item type of the adapter is that of the list, CCodaPlayback; at HEAD all four had the stand-in type CSoundEventEntry. This is the one class table that a row of the kit writes; it has two slots before and after, and both agree with Fable.exe.

## Names

131 functions get a new name. libpk has no PDB record and no RTTI, so all of them are descriptive, and rebuild/oracles/descriptive_names.tsv has a line for each with its table and slot.

- `PKCTRList` is the only class name with a direct source: the string `d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h` in Fable.exe (0x012B1D14).
- `PKCTRKeyedList`, `PKCTRMultiKeyedList` and `PKCTRUnkeyedList` are descriptive names in the style of it. The three kinds differ in Fable.exe in the comparison functions of slots 0 to 3. A keyed list has one item per key. A multi-keyed list may hold several items with one key: IsEqual compares the addresses, and items with equal keys are ordered by address. An unkeyed list compares addresses, its two key comparators report an error, and it has no FindByKey slot.
- The first argument is the class of the item, the second the type of the key, the third the function that reads the key from the item. Each was read from the instructions: the offset and width that the comparison functions read (slots 0 to 3), and the callers that fill the list.
- The function names follow the slot order of libpk/PKCTRList.h, which is landed.
- No address has two names, and no name stands on two addresses.

Descriptive names, all of this kit:

- 0x00C22F40 `PKCTRList<CStreamBuffer>::MorphToArray()`
- 0x00C22F50 `PKCTRList<CStreamBuffer>::MorphToTree()`
- 0x00C22F60 `PKCTRList<CStreamBuffer>::Find`
- 0x00C22F80 `PKCTRList<CStreamBuffer>::Remove`
- 0x00C22FA0 `PKCTRList<CStreamBuffer>::Add`
- 0x00C22FC0 `PKCTRList<CStreamBuffer>::GetFirst()`
- 0x00C22FD0 `PKCTRList<CStreamBuffer>::GetLast()`
- 0x00C22FE0 `PKCTRList<CStreamBuffer>::GetItemByIndex(long index)`
- 0x00C22FF0 `PKCTRList<CStreamBuffer>::Reserve(long count)`
- 0x00C23000 `PKCTRList<CStreamBuffer>::GetCount()`
- 0x00C23010 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::TransferAllFrom`
- 0x00C23080 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::FindByKey`
- 0x00C230A0 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsEqual`
- 0x00C230C0 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsLess`
- 0x00C230E0 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsKeyEqual`
- 0x00C23100 `PKCTRKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetLastUse>::IsKeyLess`
- 0x00C23170 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::TransferAllFrom`
- 0x00C231E0 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::FindByKey`
- 0x00C23200 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::IsEqual`
- 0x00C23220 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::IsLess`
- 0x00C23240 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::IsKeyEqual`
- 0x00C23260 `PKCTRMultiKeyedList<CStreamBuffer, unsigned long, &CStreamBuffer::GetUsers>::IsKeyLess`
- 0x00C232D0 `PKCTRUnkeyedList<CStreamBuffer>::TransferAllFrom`
- 0x00C23340 `PKCTRUnkeyedList<CStreamBuffer>::IsEqual`
- 0x00C23360 `PKCTRUnkeyedList<CStreamBuffer>::IsLess`
- 0x00C23370 `PKCTRUnkeyedList<CStreamBuffer>::IsKeyEqual`
- 0x00C23420 `PKCTRUnkeyedList<CStreamBuffer>::IsKeyLess`
- 0x00C23550 `PKCTRList<CPooledResource>::MorphToArray`
- 0x00C23560 `PKCTRList<CPooledResource>::MorphToTree`
- 0x00C23570 `PKCTRList<CPooledResource>::Find`
- 0x00C235B0 `PKCTRList<CPooledResource>::Add`
- 0x00C235D0 `PKCTRList<CPooledResource>::GetFirst()`
- 0x00C235E0 `PKCTRList<CPooledResource>::GetLast()`
- 0x00C235F0 `PKCTRList<CPooledResource>::GetItemByIndex(long index)`
- 0x00C23600 `PKCTRList<CPooledResource>::Reserve(long count)`
- 0x00C23610 `PKCTRList<CPooledResource>::GetCount()`
- 0x00C23660 `PKCTRList<CSoundControl>::MorphToArray`
- 0x00C23670 `PKCTRList<CSoundControl>::MorphToTree`
- 0x00C23680 `PKCTRList<CSoundControl>::Find`
- 0x00C236C0 `PKCTRList<CSoundControl>::Add`
- 0x00C236E0 `PKCTRList<CSoundControl>::GetFirst()`
- 0x00C236F0 `PKCTRList<CSoundControl>::GetLast()`
- 0x00C23700 `PKCTRList<CSoundControl>::GetItemByIndex(long index)`
- 0x00C23710 `PKCTRList<CSoundControl>::Reserve(long count)`
- 0x00C23720 `PKCTRList<CSoundControl>::GetCount()`
- 0x00C23770 `PKCTRList<CSoundEvent>::MorphToArray`
- 0x00C23780 `PKCTRList<CSoundEvent>::MorphToTree`
- 0x00C23790 `PKCTRList<CSoundEvent>::Find`
- 0x00C237D0 `PKCTRList<CSoundEvent>::Add`
- 0x00C237F0 `PKCTRList<CSoundEvent>::GetFirst()`
- 0x00C23800 `PKCTRList<CSoundEvent>::GetLast()`
- 0x00C23810 `PKCTRList<CSoundEvent>::GetItemByIndex(long index)`
- 0x00C23820 `PKCTRList<CSoundEvent>::Reserve(long count)`
- 0x00C23830 `PKCTRList<CSoundEvent>::GetCount()`
- 0x00C23880 `PKCTRList<CCodaPlayback>::MorphToArray`
- 0x00C23890 `PKCTRList<CCodaPlayback>::MorphToTree`
- 0x00C238A0 `PKCTRList<CCodaPlayback>::Find(const CCodaPlayback* item)`
- 0x00C238C0 `PKCTRList<CCodaPlayback>::Remove`
- 0x00C238E0 `PKCTRList<CCodaPlayback>::Add`
- 0x00C23900 `PKCTRList<CCodaPlayback>::GetFirst()`
- 0x00C23910 `PKCTRList<CCodaPlayback>::GetLast()`
- 0x00C23920 `PKCTRList<CCodaPlayback>::GetItemByIndex(long index)`
- 0x00C23930 `PKCTRList<CCodaPlayback>::Reserve(long count)`
- 0x00C23940 `PKCTRList<CCodaPlayback>::GetCount()`
- 0x00C24570 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::TransferAllFrom`
- 0x00C245E0 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::FindByKey`
- 0x00C24600 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::IsEqual`
- 0x00C24620 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::IsLess`
- 0x00C24640 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::IsKeyEqual`
- 0x00C24660 `PKCTRMultiKeyedList<CSoundEvent, unsigned long, &CSoundEvent::GetPriority>::IsKeyLess`
- 0x00C246D0 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::TransferAllFrom`
- 0x00C24740 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::FindByKey`
- 0x00C24760 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsEqual`
- 0x00C24780 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsLess`
- 0x00C247A0 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsKeyEqual`
- 0x00C247C0 `PKCTRKeyedList<CSoundEvent, CSampleRef, &CSoundEvent::GetSampleRef>::IsKeyLess`
- 0x00C24830 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::TransferAllFrom`
- 0x00C248A0 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::FindByKey`
- 0x00C248C0 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::IsEqual`
- 0x00C248E0 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::IsLess`
- 0x00C24900 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::IsKeyEqual`
- 0x00C24920 `PKCTRMultiKeyedList<CCodaPlayback, unsigned long, &CCodaPlayback::GetPriority>::IsKeyLess`
- 0x00C24940 `PKCTRList<CCodaPlayback>::ForEach(void* visitor)`
- 0x00C24990 `PKCTRItemAdapter<CCodaPlayback>::~PKCTRItemAdapter()`
- 0x00C249A0 `PKCTRItemAdapter<CCodaPlayback>::Visit(void* item)`
- 0x00C249C0 `PKCTRItemAdapter<CCodaPlayback>::`scalar deleting destructor'(unsigned int)`
- 0x00C24A30 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::TransferAllFrom`
- 0x00C24AA0 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::FindByKey`
- 0x00C24AC0 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsEqual`
- 0x00C24AE0 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsLess`
- 0x00C24B00 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsKeyEqual`
- 0x00C24B20 `PKCTRKeyedList<CStreamBuffer, CSample*, &CStreamBuffer::GetSample>::IsKeyLess`
- 0x00C24C80 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::TransferAllFrom`
- 0x00C24CF0 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::FindByKey`
- 0x00C24D10 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsEqual`
- 0x00C24D40 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsLess`
- 0x00C24D60 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyEqual`
- 0x00C24D80 `PKCTRKeyedList<CPooledResource, unsigned long, &CPooledResource::GetIndexSlot>::IsKeyLess`
- 0x00C24DE0 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::TransferAllFrom`
- 0x00C24E50 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::FindByKey`
- 0x00C24E70 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsEqual`
- 0x00C24EA0 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsLess`
- 0x00C24EC0 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsKeyEqual`
- 0x00C24EE0 `PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::IsKeyLess`
- 0x00C24F40 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::TransferAllFrom`
- 0x00C24FB0 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::FindByKey`
- 0x00C24FD0 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsEqual`
- 0x00C24FF0 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsLess`
- 0x00C25010 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsKeyEqual`
- 0x00C25030 `PKCTRMultiKeyedList<CSoundEvent, CSoundSample*, &CSoundEvent::GetSample>::IsKeyLess`
- 0x00C25C60 `CSampleRef::GetSample() const`
- 0x00C25CE0 `operator==(const CSampleRef& a, const CSampleRef& b)`
- 0x00C25D50 `operator<(const CSampleRef& a, const CSampleRef& b)`
- 0x00C30030 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::TransferAllFrom`
- 0x00C300A0 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::FindByKey`
- 0x00C300C0 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsEqual`
- 0x00C300E0 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsLess`
- 0x00C30100 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsKeyEqual`
- 0x00C30120 `PKCTRKeyedList<SDriverRecord, unsigned long, &SDriverRecord::GetNumber>::IsKeyLess`
- 0x00C30180 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::TransferAllFrom`
- 0x00C301F0 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::FindByKey`
- 0x00C30210 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsEqual`
- 0x00C30230 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsLess`
- 0x00C30250 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsKeyEqual`
- 0x00C30270 `PKCTRKeyedList<CEventRecord, CString, &CEventRecord::GetName>::IsKeyLess`
- 0x00C3B440 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::TransferAllFrom`
- 0x00C3B4B0 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::FindByKey`
- 0x00C3B4D0 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsEqual`
- 0x00C3B500 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsLess`
- 0x00C3B520 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsKeyEqual`
- 0x00C3B540 `PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::IsKeyLess`

## Headers

New: libpk/CSoundEventLists.h, libpk/CIndexNodeLists.h, libpk/CBankRecordLists.h (the list classes with their items).

New: libpk/CSoundControl.h, the interface with twelve functions that an event, a group of events and an emitter share. No name in it comes from a PDB or from the GameCODA SDK. The number and the order of the functions are read from three class tables of Fable.exe: 0x012B3674 (CSoundEvent), 0x012B40A4 (CSoundEventGroup) and 0x012B5370 (CSoundEmitter), twelve slots each. The function names are the ones that the landed rows of CSoundEvent and CSoundEventGroup already have, and those are descriptive. The class name CSoundControl is descriptive too. It is the item type of the list CSoundControlList (table 0x012B3F10), so it also stands in the template names of that list's functions. Fable.exe has no table of the class, so it is marked novtable.

Changed, each by a switch that is off by default: 

- engine/CString.h (FABLE_RETAIL_CSTRING_BANK_TRIGGER_PASS23)
- libpk/CBankProcessor.h (FABLE_RETAIL_LIBPK_BANK_RECORD_KEYS)
- libpk/CCodaPlayback.h, CPooledResource.h, CSampleRef.h, CSoundEventGroup.h, CStreamBuffer.h (FABLE_RETAIL_LIBPK_LIST_KEYS, the key functions of the items; in CSampleRef.h also FABLE_RETAIL_CSAMPLEREF_GETSAMPLE)
- libpk/CCodaPlayback.h, CSoundEventGroup.h, CSoundEventManager.h, CSoundEventSet.h (FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG: the tag of CSoundEvent alone)
- libpk/CSoundEventList.h (its struct tag also without FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT)
- libpk/PKCTRKeyedList.h (FABLE_RETAIL_PKCTRUNKEYEDLIST)


The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Callers

OPEN_CALLERS.tsv names four landed callers of 0x00C25C60 (`CSampleRef::GetSample`): 0x00C20880, 0x00C20950, 0x00C20B00 and 0x00C21780. They bind other names, which stood there at HEAD and which this kit does not retire. No other landed row calls one of the renamed functions by name; the lists reach them through the tables.

## Thin rows

The two operators of CSampleRef and `GetSample` are one unit now. Both operators call `GetSample` out of line and keep a register across the call, so the compiler had its body in view; the three stand side by side in Fable.exe. The library has no PDB, so the shared file is our reading. At HEAD each operator had a copy of the function under another name; under the right name that would be a second strong definition.

- 0x00C25CE0, 0x00C25D50 of 0x00C25C60
- 0x00C3B4D0, 0x00C3B500, 0x00C3B520, 0x00C3B540 of 0x00C3B0B0

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** Four objects hold class tables: 0x00C24940, 0x00C24990, 0x00C249C0 and the unwind row 0x01213050. Each holds 0x012B3BA0 (the item adapter) and its base 0x012B1C90, two slots each, and both agree with Fable.exe in every slot and in length, before and after the kit (vtgate2.py, vtown.py, slot0.py). Only the name of 0x012B3BA0 changes, from PKCTRItemAdapter<CSoundEventEntry> to PKCTRItemAdapter<CCodaPlayback>; VT_GONE.tsv has a line for each of the four rows.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** No landed object outside the kit defines one of the new names. 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 84 homes, 0x00C23010, 0x00C23080, 0x00C230A0, 0x00C230C0, 0x00C230E0, 0x00C23100, 0x00C23170, 0x00C231E0, 0x00C23200, 0x00C23220, 0x00C23240, 0x00C23260, 0x00C232D0, 0x00C23340, 0x00C23360, 0x00C23370, 0x00C23420, 0x00C23550, 0x00C23560, 0x00C23570, 0x00C235B0, 0x00C23660, 0x00C23670, 0x00C23680, 0x00C236C0, 0x00C23770, 0x00C23780, 0x00C23790, 0x00C237D0, 0x00C23880, 0x00C23890, 0x00C238E0, 0x00C24570, 0x00C245E0, 0x00C24600, 0x00C24620, 0x00C24640, 0x00C24660, 0x00C246D0, 0x00C24740, 0x00C24760, 0x00C24780, 0x00C247A0, 0x00C247C0, 0x00C24830, 0x00C248A0, 0x00C248C0, 0x00C248E0, 0x00C24900, 0x00C24920, 0x00C24A30, 0x00C24AA0, 0x00C24AC0, 0x00C24AE0, 0x00C24B00, 0x00C24B20, 0x00C24C80, 0x00C24CF0, 0x00C24DE0, 0x00C24E50, 0x00C24F40, 0x00C24FB0, 0x00C24FD0, 0x00C24FF0, 0x00C25010, 0x00C25030, 0x00C30030, 0x00C300A0, 0x00C300C0, 0x00C300E0, 0x00C30100, 0x00C30120, 0x00C30180, 0x00C301F0, 0x00C30210, 0x00C30230, 0x00C30250, 0x00C30270, 0x00C3B440, 0x00C3B4B0, 0x00C3B4D0, 0x00C3B500, 0x00C3B520, 0x00C3B540, go from strong to pick-any. All are members of class templates, so the language rule makes them pick-any. The two unwind rows 0x01212EA0 and 0x01212EC0 change with their parents 0x00C23370 and 0x00C23420. No other home changes. Of these 0x00C23370 0x00C23420 (IsKeyEqual and IsKeyLess of PKCTRUnkeyedList, one pair per item class) have an unwind row of their own (0x01212EA0, 0x01212EC0), and the check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they stand there and on the list of account A. Proof: each of them loads the address of the file name d:/dev/audio/ver_fable_1.5_b/libpk/PKCTRList.h (with backslashes, 0x012B1D14) for its own error text in Fable.exe (0x00C23391: mov edx, 0x12B1D14), so its body stood in that header.
- **Tests.** All 135 rows have their test and pass it with the text of the kit (kit_tests.log). The tests of 0x00C25C60, 0x00C25CE0 and 0x00C25D50 are host models, as at HEAD: they check the behaviour on a class of their own and do not link the row.
- **Rows that include the headers or a changed source (--headers).** 1,375 landed rows outside the changes include one of the eleven changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 135 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 96 addresses that got a name: 94 end as agree_descriptive and 2 as agree_std. 47 of them had a generated link-only name, 47 a stand-in and 2 no known state.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): one line, `??M@YI_NABVCSampleRef@@0@Z` (0x00C25D50). The PDB signature it is compared with belongs to `operator<` of another class, CStreamingGlyphAdjustment. Both are global operators with the same spelling before the class name, so it is no conflict.

**LEFT.tsv.** No line: all 135 rows proved.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 1de6ee7892; stage sha 6d6fdbf8bd3c120084b268cfeacf0aec7ccd229d.

## Landing

- Queue subject: land: names for the functions in the audio library's list tables, 135 rows
- Body: 135 rows, 132 of them edited. The functions in the slots of 13 list tables of the audio library get descriptive names from one family of list templates, from three new shared headers. C_PKTABLES_2 then writes the tables.
