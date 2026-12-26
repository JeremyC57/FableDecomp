
| Table | Class | Stored at |
|---|---|---|
| 0x012B7C10 | `PKCTRMultiKeyedList<class CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime(void) const>` | 0x00C452D9 |
| 0x012B7DB0 | `PKCTRKeyedList<struct SRegionNode, struct SRegionLookupKey, &SRegionNode::GetKey(void) const>` | 0x00C46B99 |
| 0x012B7EF8 | `PKCTRMultiKeyedList<class CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime(void) const>` | 0x00C47989 |

| Slot | 0x012B7C10 | 0x012B7DB0 | 0x012B7EF8 |
|---|---|---|---|
| 0 | 0x00C45380 PKCTRMultiKeyedList::IsEqual | 0x00C46C40 PKCTRKeyedList::IsEqual | 0x00C47A30 PKCTRMultiKeyedList::IsEqual |
| 1 | 0x00C453A0 PKCTRMultiKeyedList::IsLess | 0x00C46C60 PKCTRKeyedList::IsLess | 0x00C47A50 PKCTRMultiKeyedList::IsLess |
| 2 | 0x00C453C0 PKCTRMultiKeyedList::IsKeyEqual | 0x00C46C80 PKCTRKeyedList::IsKeyEqual | 0x00C47A70 PKCTRMultiKeyedList::IsKeyEqual |
| 3 | 0x00C453E0 PKCTRMultiKeyedList::IsKeyLess | 0x00C46CA0 PKCTRKeyedList::IsKeyLess | 0x00C47A90 PKCTRMultiKeyedList::IsKeyLess |
| 4 | 0x00C45400 PKCTRMultiKeyedList::deleting destructor | 0x00C46CC0 PKCTRKeyedList::deleting destructor | 0x00C47AB0 PKCTRMultiKeyedList::deleting destructor |
| 5 | 0x00C45120 PKCTRList::MorphToArray | 0x00C469F0 PKCTRList::MorphToArray | 0x00C47620 PKCTRList::MorphToArray |
| 6 | 0x00C45130 PKCTRList::MorphToTree | 0x00C46A00 PKCTRList::MorphToTree | 0x00C47630 PKCTRList::MorphToTree |
| 7 | 0x00C45140 PKCTRList::Find | 0x00C46A10 PKCTRList::Find | 0x00C47640 PKCTRList::Find |
| 8 | 0x00C45160 PKCTRList::Remove | 0x00C46A30 PKCTRList::Remove | 0x00C47660 PKCTRList::Remove |
| 9 | 0x00C45180 PKCTRList::Add | 0x00C46A50 PKCTRList::Add | 0x00C47680 PKCTRList::Add |
| 10 | 0x00C45220 PKCTRList::ForEach | 0x00C46AF0 PKCTRList::ForEach | 0x00C47830 PKCTRList::ForEach |
| 11 | 0x00C451A0 PKCTRList::GetFirst | 0x00C46A70 PKCTRList::GetFirst | 0x00C476A0 PKCTRList::GetFirst |
| 12 | 0x00C451B0 PKCTRList::GetLast | 0x00C46A80 PKCTRList::GetLast | 0x00C476B0 PKCTRList::GetLast |
| 13 | 0x00C451C0 PKCTRList::GetItemByIndex | 0x00C46A90 PKCTRList::GetItemByIndex | 0x00C476C0 PKCTRList::GetItemByIndex |
| 14 | 0x00C451D0 PKCTRList::Reserve | 0x00C46AA0 PKCTRList::Reserve | 0x00C476D0 PKCTRList::Reserve |
| 15 | 0x00C451E0 PKCTRList::GetCount | 0x00C46AB0 PKCTRList::GetCount | 0x00C476E0 PKCTRList::GetCount |
| 16 | 0x00C452F0 PKCTRMultiKeyedList::TransferAllFrom | 0x00C46BB0 PKCTRKeyedList::TransferAllFrom | 0x00C479A0 PKCTRMultiKeyedList::TransferAllFrom |
| 17 | 0x00C45360 PKCTRMultiKeyedList::FindByKey | 0x00C46C20 PKCTRKeyedList::FindByKey | 0x00C47A10 PKCTRMultiKeyedList::FindByKey |

| Table | Class | Stored at |
|---|---|---|
| 0x012B7BC8 | `PKCTRList<class CAmbientEvent>` | 0x00C45106 |
| 0x012B7D68 | `PKCTRList<struct SRegionNode>` | 0x00C469D6 |

| Slot | 0x012B7BC8 | 0x012B7D68 |
|---|---|---|
| 0 | 0x00BFEA08 __purecall | 0x00BFEA08 __purecall |
| 1 | 0x00BFEA08 __purecall | 0x00BFEA08 __purecall |
| 2 | 0x00BFEA08 __purecall | 0x00BFEA08 __purecall |
| 3 | 0x00BFEA08 __purecall | 0x00BFEA08 __purecall |
| 4 | 0x00C451F0 PKCTRList::deleting destructor | 0x00C46AC0 PKCTRList::deleting destructor |
| 5 | 0x00C45120 PKCTRList::MorphToArray | 0x00C469F0 PKCTRList::MorphToArray |
| 6 | 0x00C45130 PKCTRList::MorphToTree | 0x00C46A00 PKCTRList::MorphToTree |
| 7 | 0x00C45140 PKCTRList::Find | 0x00C46A10 PKCTRList::Find |
| 8 | 0x00C45160 PKCTRList::Remove | 0x00C46A30 PKCTRList::Remove |
| 9 | 0x00C45180 PKCTRList::Add | 0x00C46A50 PKCTRList::Add |
| 10 | 0x00C45220 PKCTRList::ForEach | 0x00C46AF0 PKCTRList::ForEach |
| 11 | 0x00C451A0 PKCTRList::GetFirst | 0x00C46A70 PKCTRList::GetFirst |
| 12 | 0x00C451B0 PKCTRList::GetLast | 0x00C46A80 PKCTRList::GetLast |
| 13 | 0x00C451C0 PKCTRList::GetItemByIndex | 0x00C46A90 PKCTRList::GetItemByIndex |
| 14 | 0x00C451D0 PKCTRList::Reserve | 0x00C46AA0 PKCTRList::Reserve |
| 15 | 0x00C451E0 PKCTRList::GetCount | 0x00C46AB0 PKCTRList::GetCount |

| Row with a record | Tables in it |
|---|---|
| 0x00C44EB0 | 0x012B7BC8, 0x012B7C10 |
| 0x00C45210 | 0x012B7BC8, 0x012B7C10 |
| 0x00C45400 | 0x012B7BC8, 0x012B7C10 |
| 0x00C45660 | 0x012B7BC8, 0x012B7C10 |
| 0x00C456B0 | 0x012B7BC8, 0x012B7C10 |
| 0x00C457A0 | 0x012B7BC8, 0x012B7C10 |
| 0x00C467D0 | 0x012B7D68, 0x012B7DB0 |
| 0x00C46AC0 | 0x012B7D68 |
| 0x00C46AE0 | 0x012B7D68, 0x012B7DB0 |
| 0x00C46CC0 | 0x012B7D68, 0x012B7DB0 |
| 0x00C46CE0 | 0x012B7D68, 0x012B7DB0 |
| 0x00C46D30 | 0x012B7D68, 0x012B7DB0 |
| 0x00C46D80 | 0x012B7D68, 0x012B7DB0 |
| 0x00C47340 | 0x012B7EF8 |
| 0x00C47820 | 0x012B7EF8 |
| 0x00C47AB0 | 0x012B7EF8 |
| 0x00C47D10 | 0x012B7EF8 |
| 0x00C47D60 | 0x012B7EF8 |
| 0x00C47E50 | 0x012B7EF8 |
| 0x01215369 | 0x012B7BC8, 0x012B7C10 |
| 0x01215374 | 0x012B7BC8, 0x012B7C10 |
| 0x0121537F | 0x012B7BC8, 0x012B7C10 |
| 0x01215387 | 0x012B7BC8, 0x012B7C10 |
| 0x01215392 | 0x012B7BC8, 0x012B7C10 |
| 0x01215460 | 0x012B7BC8, 0x012B7C10 |
| 0x01215480 | 0x012B7BC8, 0x012B7C10 |
| 0x01215575 | 0x012B7D68, 0x012B7DB0 |
| 0x012155D0 | 0x012B7D68, 0x012B7DB0 |
| 0x012155F0 | 0x012B7D68, 0x012B7DB0 |
| 0x01215670 | 0x012B7EF8 |
| 0x01215678 | 0x012B7EF8 |
| 0x01215683 | 0x012B7EF8 |
| 0x0121568B | 0x012B7EF8 |
| 0x01215750 | 0x012B7EF8 |
| 0x01215770 | 0x012B7EF8 |
