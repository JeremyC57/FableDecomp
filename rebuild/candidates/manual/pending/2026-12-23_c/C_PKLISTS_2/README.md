# C_PKLISTS_2: the functions in the slots of the atmosphere system's list tables get their names

Account C link-first kit, 106 rows. 100 are edited. The other 6 are unwind rows that include an edited file (0x01214600, 0x01214620, 0x01215420, 0x01215440, 0x01215710, 0x01215730); only their first comment line changes, it names the parent function by its new name. It lands before C_PKTABLES_3: that kit writes the 14 class tables whole, and this one names the functions that stand in them. No row of this kit writes one of these tables.

## Why

This is the second half of C_PKLISTS_1. The audio library (libpk) has a family of typed lists: a list class with its key type derives from `PKCTRKeyedList`, `PKCTRMultiKeyedList` or `PKCTRUnkeyedList`, which derive from `PKCTRList`. A keyed or multi-keyed list table has 18 slots, an unkeyed one 17: it has no `FindByKey`. At HEAD the functions in the slots have stand-in names, each invented for its own address, so a class table written by the compiler could not match them. With the names of this kit every slot has the function that the compiler names there.

## Where each function stands

`slot:function`. A star marks a function that C_PKTABLES_3 lands (the deleting destructor, slot 4). A minus marks one that neither kit edits; it has its name at HEAD.

| List class | Table | Slots |
|---|---|---|
| CResourceSoundList | 0x012B4268 | 0:0x00C2B300 1:0x00C2B320 2:0x00C2B340 3:0x00C2B360 4:0x00C2B640* 5:0x00C2AD20 6:0x00C2AD30 7:0x00C2AD40 8:0x00C2AD60- 9:0x00C2AD80 10:0x00C2B030- 11:0x00C2ADA0 12:0x00C2ADB0 13:0x00C2ADC0 14:0x00C2ADD0 15:0x00C2ADE0 16:0x00C2B270 17:0x00C2B2E0 |
| CResourceKeyIndex | 0x012B42B0 | 0:0x00C2B460 1:0x00C2B480 2:0x00C2B4A0 3:0x00C2B4C0 4:0x00C2B660* 5:0x00C2AE30 6:0x00C2AE40 7:0x00C2AE50 8:0x00C2AE70- 9:0x00C2AE90 10:0x00C2B0D0- 11:0x00C2AEB0 12:0x00C2AEC0 13:0x00C2AED0 14:0x00C2AEE0 15:0x00C2AEF0 16:0x00C2B3D0 17:0x00C2B440 |
| CResourceOwnerIndex | 0x012B42F8 | 0:0x00C2B5C0 1:0x00C2B5E0 2:0x00C2B600 3:0x00C2B620 4:0x00C2B680* 5:0x00C2AE30 6:0x00C2AE40 7:0x00C2AE50 8:0x00C2AE70- 9:0x00C2AE90 10:0x00C2B0D0- 11:0x00C2AEB0 12:0x00C2AEC0 13:0x00C2AED0 14:0x00C2AEE0 15:0x00C2AEF0 16:0x00C2B530 17:0x00C2B5A0 |
| CGridCursorList | 0x012B4460 | 0:0x00C2B750 1:0x00C2B780 2:0x00C2B7B0 3:0x00C2B7E0 4:0x00C2BA80* 5:0x00C2AF40- 6:0x00C2AF50- 7:0x00C2AF60- 8:0x00C2AF80- 9:0x00C2AFA0- 10:0x00C2B180- 11:0x00C2AFC0- 12:0x00C2AFD0- 13:0x00C2AFE0- 14:0x00C2AFF0- 15:0x00C2B000- 16:0x00C2B6C0 17:0x00C2B730 |
| CEmitterKeyIndex | 0x012B4510 | 0:0x00C2C250 1:0x00C2C270 2:0x00C2C290 3:0x00C2C2B0 4:0x00C2C2D0* 5:0x00C2BFD0- 6:0x00C2BFE0- 7:0x00C2BFF0- 8:0x00C2C010- 9:0x00C2C030- 10:0x00C2C0D0- 11:0x00C2C050- 12:0x00C2C060- 13:0x00C2C070- 14:0x00C2C080- 15:0x00C2C090- 16:0x00C2C1C0 17:0x00C2C230 |
| CEmitterSourceIndex | 0x012B45E8 | 0:0x00C2C3A0 1:0x00C2C3C0 2:0x00C2C3E0 3:0x00C2C400 4:0x00C2C570* 5:0x00C2BFD0- 6:0x00C2BFE0- 7:0x00C2BFF0- 8:0x00C2C010- 9:0x00C2C030- 10:0x00C2C0D0- 11:0x00C2C050- 12:0x00C2C060- 13:0x00C2C070- 14:0x00C2C080- 15:0x00C2C090- 16:0x00C2C310 17:0x00C2C380 |
| CSampleHeaderList | 0x012B4B48 | 0:0x00C2FF70 1:0x00C2FF90 2:0x00C2FFB0 3:0x00C2FFD0 4:0x00C303A0* 5:0x00C2F4C0- 6:0x00C2F4D0- 7:0x00C2F4E0- 8:0x00C2F500- 9:0x00C2F520- 10:0x00C2F980- 11:0x00C2F540- 12:0x00C2F550- 13:0x00C2F560- 14:0x00C2F570- 15:0x00C2F580- 16:0x00C2FEE0 17:0x00C2FF50 |
| CLoadMessageList | 0x012B4CC0 | 0:0x00C30D30 1:0x00C30D50 2:0x00C30D70 3:0x00C30D90 4:0x00C30E70* 5:0x00C30AE0- 6:0x00C30AF0- 7:0x00C30B00- 8:0x00C30B20- 9:0x00C30B40- 10:0x00C30BE0- 11:0x00C30B60- 12:0x00C30B70- 13:0x00C30B80- 14:0x00C30B90- 15:0x00C30BA0- 16:0x00C30CA0 17:0x00C30D10 |
| CAllocationRegistry | 0x012B5180 | 0:0x00C36A10 1:0x00C36A30 2:0x00C36A50 3:0x00C36A70 4:0x00C36B50* 5:0x00C367C0- 6:0x00C367D0- 7:0x00C367E0- 8:0x00C36800- 9:0x00C36820- 10:0x00C368C0- 11:0x00C36840- 12:0x00C36850- 13:0x00C36860- 14:0x00C36870- 15:0x00C36880- 16:0x00C36980 17:0x00C369F0 |
| CResourceWorldList | 0x012B51F0 | 0:0x00C37530 1:0x00C37550 2:0x00C37560 3:0x00C37610 4:0x00C376C0* 5:0x00C2AE30 6:0x00C2AE40 7:0x00C2AE50 8:0x00C2AE70- 9:0x00C2AE90 10:0x00C2B0D0- 11:0x00C2AEB0 12:0x00C2AEC0 13:0x00C2AED0 14:0x00C2AEE0 15:0x00C2AEF0 16:0x00C374C0 |
| CAmbientSourceList | 0x012B5328 | 0:0x00C381C0 1:0x00C381E0 2:0x00C38200 3:0x00C38220 4:0x00C38300* 5:0x00C37F70- 6:0x00C37F80- 7:0x00C37F90- 8:0x00C37FB0- 9:0x00C37FD0- 10:0x00C38070- 11:0x00C37FF0- 12:0x00C38000- 13:0x00C38010- 14:0x00C38020- 15:0x00C38030- 16:0x00C38130 17:0x00C381A0 |
| CDriverIndexList | 0x012B5578 | 0:0x00C3AF40 1:0x00C3AF70 2:0x00C3AF90 3:0x00C3AFB0 4:0x00C3B090* 5:0x00C3ACF0- 6:0x00C3AD00- 7:0x00C3AD10- 8:0x00C3AD30- 9:0x00C3AD50- 10:0x00C3ADF0- 11:0x00C3AD70- 12:0x00C3AD80- 13:0x00C3AD90- 14:0x00C3ADA0- 15:0x00C3ADB0- 16:0x00C3AEB0 17:0x00C3AF20 |
| CAmbientSoundList | 0x012B7CE8 | 0:0x00C454B0 1:0x00C454D0 2:0x00C454E0 3:0x00C45590 4:0x00C457C0* 5:0x00C2AD20 6:0x00C2AD30 7:0x00C2AD40 8:0x00C2AD60- 9:0x00C2AD80 10:0x00C2B030- 11:0x00C2ADA0 12:0x00C2ADB0 13:0x00C2ADC0 14:0x00C2ADD0 15:0x00C2ADE0 16:0x00C45440 |
| CAmbientChannelList | 0x012B7FD0 | 0:0x00C47B60 1:0x00C47B80 2:0x00C47B90 3:0x00C47C40 4:0x00C47E70* 5:0x00C47730- 6:0x00C47740- 7:0x00C47750- 8:0x00C47770- 9:0x00C47790- 10:0x00C478E0- 11:0x00C477B0- 12:0x00C477C0- 13:0x00C477D0- 14:0x00C477E0- 15:0x00C477F0- 16:0x00C47AF0 17:0x00BFEA08- |

Rows of the kit that stand in none of these tables:

- 0x00C3AB20: `GetKey` of SDriverIndexNode. The comparison functions of the list of driver numbers are thin rows of its file.

## Names

99 functions get a new name. libpk has no PDB record and no RTTI, so all of them are descriptive, and rebuild/oracles/descriptive_names.tsv has a line for each with its table and slot.

- `PKCTRList` is the only class name with a direct source: the string `d:\dev\audio\ver_fable_1.5_b\libpk\PKCTRList.h` in Fable.exe (0x012B1D14).
- `PKCTRKeyedList`, `PKCTRMultiKeyedList` and `PKCTRUnkeyedList` are descriptive names in the style of it. The three kinds differ in Fable.exe in the comparison functions of slots 0 to 3. A keyed list has one item per key. A multi-keyed list may hold several items with one key: IsEqual compares the addresses, and items with equal keys are ordered by address. An unkeyed list compares addresses, its two key comparators report an error, and it has no FindByKey slot.
- C_PKLISTS_1 brought the templates `PKCTRKeyedList`, `PKCTRMultiKeyedList` and `PKCTRUnkeyedList`; its README says what the names rest on.
- The first argument is the class of the item, the second the type of the key, the third the function that reads the key from the item. Each was read from the instructions: the offset and width that the comparison functions read (slots 0 to 3), and the callers that fill the list.
- The function names follow the slot order of libpk/PKCTRList.h, which is landed.
- No address has two names, and no name stands on two addresses.

Descriptive names, all of this kit:

- 0x00C2AD20 `PKCTRList<CSoundResource>::MorphToArray`
- 0x00C2AD30 `PKCTRList<CSoundResource>::MorphToTree`
- 0x00C2AD40 `PKCTRList<CSoundResource>::Find`
- 0x00C2AD80 `PKCTRList<CSoundResource>::Add`
- 0x00C2ADA0 `PKCTRList<CSoundResource>::GetFirst()`
- 0x00C2ADB0 `PKCTRList<CSoundResource>::GetLast()`
- 0x00C2ADC0 `PKCTRList<CSoundResource>::GetItemByIndex(long index)`
- 0x00C2ADD0 `PKCTRList<CSoundResource>::Reserve(long count)`
- 0x00C2ADE0 `PKCTRList<CSoundResource>::GetCount()`
- 0x00C2AE30 `PKCTRList<CResourceWorld>::MorphToArray`
- 0x00C2AE40 `PKCTRList<CResourceWorld>::MorphToTree`
- 0x00C2AE50 `PKCTRList<CResourceWorld>::Find`
- 0x00C2AE90 `PKCTRList<CResourceWorld>::Add`
- 0x00C2AEB0 `PKCTRList<CResourceWorld>::GetFirst()`
- 0x00C2AEC0 `PKCTRList<CResourceWorld>::GetLast()`
- 0x00C2AED0 `PKCTRList<CResourceWorld>::GetItemByIndex(long index)`
- 0x00C2AEE0 `PKCTRList<CResourceWorld>::Reserve(long count)`
- 0x00C2AEF0 `PKCTRList<CResourceWorld>::GetCount()`
- 0x00C2B270 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::TransferAllFrom`
- 0x00C2B2E0 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::FindByKey`
- 0x00C2B300 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsEqual`
- 0x00C2B320 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsLess`
- 0x00C2B340 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsKeyEqual`
- 0x00C2B360 `PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::IsKeyLess`
- 0x00C2B3D0 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::TransferAllFrom`
- 0x00C2B440 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::FindByKey`
- 0x00C2B460 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsEqual`
- 0x00C2B480 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsLess`
- 0x00C2B4A0 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsKeyEqual`
- 0x00C2B4C0 `PKCTRKeyedList<CResourceWorld, unsigned long, &CResourceWorld::GetHandle>::IsKeyLess`
- 0x00C2B530 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::TransferAllFrom`
- 0x00C2B5A0 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::FindByKey`
- 0x00C2B5C0 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsEqual`
- 0x00C2B5E0 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsLess`
- 0x00C2B600 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsKeyEqual`
- 0x00C2B620 `PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::IsKeyLess`
- 0x00C2B6C0 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::TransferAllFrom`
- 0x00C2B730 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::FindByKey`
- 0x00C2B750 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsEqual`
- 0x00C2B780 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsLess`
- 0x00C2B7B0 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsKeyEqual`
- 0x00C2B7E0 `PKCTRKeyedList<CGridCursor, float, &CGridCursor::GetCellSize>::IsKeyLess`
- 0x00C2C1C0 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::TransferAllFrom`
- 0x00C2C230 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::FindByKey`
- 0x00C2C250 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsEqual`
- 0x00C2C270 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsLess`
- 0x00C2C290 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsKeyEqual`
- 0x00C2C2B0 `PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>::IsKeyLess`
- 0x00C2C310 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::TransferAllFrom`
- 0x00C2C380 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::FindByKey`
- 0x00C2C3A0 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsEqual`
- 0x00C2C3C0 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsLess`
- 0x00C2C3E0 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsKeyEqual`
- 0x00C2C400 `PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>::IsKeyLess`
- 0x00C2FEE0 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::TransferAllFrom`
- 0x00C2FF50 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::FindByKey`
- 0x00C2FF70 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsEqual`
- 0x00C2FF90 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsLess`
- 0x00C2FFB0 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsKeyEqual`
- 0x00C2FFD0 `PKCTRKeyedList<SSampleHeader, unsigned long, &SSampleHeader::GetNumber>::IsKeyLess`
- 0x00C30CA0 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::TransferAllFrom`
- 0x00C30D10 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::FindByKey`
- 0x00C30D30 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsEqual`
- 0x00C30D50 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsLess`
- 0x00C30D70 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsKeyEqual`
- 0x00C30D90 `PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsKeyLess`
- 0x00C36980 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::TransferAllFrom`
- 0x00C369F0 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::FindByKey`
- 0x00C36A10 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsEqual`
- 0x00C36A30 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsLess`
- 0x00C36A50 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsKeyEqual`
- 0x00C36A70 `PKCTRKeyedList<CAmbientEmitter, CAmbientDef*, &CAmbientEmitter::GetDefinition>::IsKeyLess`
- 0x00C374C0 `PKCTRUnkeyedList<CResourceWorld>::TransferAllFrom`
- 0x00C37530 `PKCTRUnkeyedList<CResourceWorld>::IsEqual`
- 0x00C37550 `PKCTRUnkeyedList<CResourceWorld>::IsLess`
- 0x00C37560 `PKCTRUnkeyedList<CResourceWorld>::IsKeyEqual`
- 0x00C37610 `PKCTRUnkeyedList<CResourceWorld>::IsKeyLess`
- 0x00C38130 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::TransferAllFrom`
- 0x00C381A0 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::FindByKey`
- 0x00C381C0 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsEqual`
- 0x00C381E0 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsLess`
- 0x00C38200 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsKeyEqual`
- 0x00C38220 `PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>::IsKeyLess`
- 0x00C3AEB0 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::TransferAllFrom`
- 0x00C3AF20 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::FindByKey`
- 0x00C3AF40 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsEqual`
- 0x00C3AF70 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsLess`
- 0x00C3AF90 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsKeyEqual`
- 0x00C3AFB0 `PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::IsKeyLess`
- 0x00C45440 `PKCTRUnkeyedList<CSoundResource>::TransferAllFrom`
- 0x00C454B0 `PKCTRUnkeyedList<CSoundResource>::IsEqual`
- 0x00C454D0 `PKCTRUnkeyedList<CSoundResource>::IsLess`
- 0x00C454E0 `PKCTRUnkeyedList<CSoundResource>::IsKeyEqual`
- 0x00C45590 `PKCTRUnkeyedList<CSoundResource>::IsKeyLess`
- 0x00C47AF0 `PKCTRUnkeyedList<CAmbientChannel>::TransferAllFrom`
- 0x00C47B60 `PKCTRUnkeyedList<CAmbientChannel>::IsEqual`
- 0x00C47B80 `PKCTRUnkeyedList<CAmbientChannel>::IsLess`
- 0x00C47B90 `PKCTRUnkeyedList<CAmbientChannel>::IsKeyEqual`
- 0x00C47C40 `PKCTRUnkeyedList<CAmbientChannel>::IsKeyLess`

## Headers

New: libpk/CResourceLists.h, CAmbientSoundList.h (the ambient emitter's sounds; CResourceLists.h includes it), CGridCursorList.h, CEmitterLists.h, CAmbientEmitterList.h, CAmbientSourceList.h, CAmbientTriggerLists.h and CLoadMessageList.h (the list classes with their items), and libpk/CSoundEmitter.h (the emitter, which stands on the interface of libpk/CSoundControl.h).

Changed, each by a switch that is off by default: libpk/CAmbientEvent.h, CAmbientSource.h, CAmbientTrigger.h and CGridCursor.h get the key function of their list (FABLE_RETAIL_CAMBIENTEMITTER_LIST_KEY, _CAMBIENTSOURCE_LIST_KEY, _CAMBIENTTRIGGER_LIST_KEY, _CGRIDCURSOR_LIST_KEY). CGridCursor.h also gets FABLE_RETAIL_CGRIDCURSOR_LIFETIME, the constructor, the destructor and the item list with its class, which C_PKTABLES_3 uses.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Callers

No landed row calls one of the renamed functions by name; the lists reach them through the tables.

## Thin rows

- 0x00C3AF40, 0x00C3AF70, 0x00C3AF90, 0x00C3AFB0 of 0x00C3AB20

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table, so no table changes with it. The slots above were read in Fable.exe by script.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 89 homes, 0x00C2AD20, 0x00C2AD30, 0x00C2AD40, 0x00C2AD80, 0x00C2AE30, 0x00C2AE40, 0x00C2AE50, 0x00C2AE90, 0x00C2B270, 0x00C2B2E0, 0x00C2B300, 0x00C2B320, 0x00C2B340, 0x00C2B360, 0x00C2B3D0, 0x00C2B440, 0x00C2B460, 0x00C2B480, 0x00C2B4A0, 0x00C2B4C0, 0x00C2B530, 0x00C2B5A0, 0x00C2B5C0, 0x00C2B5E0, 0x00C2B600, 0x00C2B620, 0x00C2B6C0, 0x00C2B730, 0x00C2B750, 0x00C2B780, 0x00C2B7B0, 0x00C2B7E0, 0x00C2C1C0, 0x00C2C230, 0x00C2C250, 0x00C2C270, 0x00C2C290, 0x00C2C2B0, 0x00C2C310, 0x00C2C380, 0x00C2C3A0, 0x00C2C3C0, 0x00C2C3E0, 0x00C2C400, 0x00C2FEE0, 0x00C2FF50, 0x00C2FF70, 0x00C2FF90, 0x00C2FFB0, 0x00C2FFD0, 0x00C30CA0, 0x00C30D10, 0x00C30D30, 0x00C30D50, 0x00C30D70, 0x00C30D90, 0x00C36980, 0x00C369F0, 0x00C36A10, 0x00C36A30, 0x00C36A50, 0x00C36A70, 0x00C374C0, 0x00C37530, 0x00C37550, 0x00C37560, 0x00C37610, 0x00C38130, 0x00C381A0, 0x00C381C0, 0x00C381E0, 0x00C38200, 0x00C38220, 0x00C3AEB0, 0x00C3AF20, 0x00C3AF40, 0x00C3AF70, 0x00C3AF90, 0x00C3AFB0, 0x00C45440, 0x00C454B0, 0x00C454D0, 0x00C454E0, 0x00C45590, 0x00C47AF0, 0x00C47B60, 0x00C47B80, 0x00C47B90, 0x00C47C40, go from strong to pick-any. 83 are members of class templates (0x00C2AD20 0x00C2AD30 0x00C2AD40 0x00C2AD80 0x00C2AE30 0x00C2AE40 0x00C2AE50 0x00C2AE90 0x00C2B270 0x00C2B2E0 0x00C2B300 0x00C2B320 0x00C2B340 0x00C2B360 0x00C2B3D0 0x00C2B440 0x00C2B460 0x00C2B480 0x00C2B4A0 0x00C2B4C0 0x00C2B530 0x00C2B5A0 0x00C2B5C0 0x00C2B5E0 0x00C2B600 0x00C2B620 0x00C2B6C0 0x00C2B730 0x00C2B750 0x00C2B780 0x00C2B7B0 0x00C2B7E0 0x00C2C1C0 0x00C2C230 0x00C2C250 0x00C2C270 0x00C2C290 0x00C2C2B0 0x00C2C310 0x00C2C380 0x00C2C3A0 0x00C2C3C0 0x00C2C3E0 0x00C2C400 0x00C2FEE0 0x00C2FF50 0x00C2FF70 0x00C2FF90 0x00C2FFB0 0x00C2FFD0 0x00C30CA0 0x00C30D10 0x00C30D30 0x00C30D50 0x00C30D70 0x00C30D90 0x00C36980 0x00C369F0 0x00C36A10 0x00C36A30 0x00C36A50 0x00C36A70 0x00C374C0 0x00C37530 0x00C37550 0x00C38130 0x00C381A0 0x00C381C0 0x00C381E0 0x00C38200 0x00C38220 0x00C3AEB0 0x00C3AF20 0x00C3AF40 0x00C3AF70 0x00C3AF90 0x00C3AFB0 0x00C45440 0x00C454B0 0x00C454D0 0x00C47AF0 0x00C47B60 0x00C47B80): the language rule makes them pick-any. 6 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C37560 0x00C37610 0x00C454E0 0x00C45590 0x00C47B90 0x00C47C40). The 6 unwind rows of such a home change with it: 0x01214600 0x01214620 0x01215420 0x01215440 0x01215710 0x01215730. No other home changes. Of these 0x00C37560 0x00C37610 0x00C454E0 0x00C45590 0x00C47B90 0x00C47C40 (IsKeyEqual and IsKeyLess of PKCTRUnkeyedList, one pair per item class) have an unwind row of their own (0x01214600, 0x01214620, 0x01215420, 0x01215440, 0x01215710, 0x01215730), and the check of an unwind row takes the change of its parent only from HOME_CHANGE.tsv, so they stand there and on the list of account A. Proof: each of them loads the address of the file name d:/dev/audio/ver_fable_1.5_b/libpk/PKCTRList.h (with backslashes, 0x012B1D14) for its own error text in Fable.exe, so its body stood in that header.
- **Tests.** All 106 rows have a test and pass it with the text of the kit (kit_tests.log). They are host models, as at HEAD: they check the behaviour on a class of their own and do not link the row; the kit changes none of them.
- **Rows that include the headers or a changed source (--headers).** 80 landed rows outside the changes include one of the 4 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 106 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 69 addresses that got a name: 67 end as agree_descriptive, 2 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no difference.

**LEFT.tsv.** No line: all 106 rows proved.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 20ec87c716; stage sha 3544ca1198ab6b5ce338faf76b2ea9ab3c5f1638.

## Landing

- Queue subject: land: names for the functions in the atmosphere system's list tables, 106 rows
- Body: 106 rows, 100 of them edited. The functions in the slots of 14 list tables of the atmosphere system get descriptive names from one family of list templates, from new shared headers. C_PKTABLES_3 then writes the tables.
