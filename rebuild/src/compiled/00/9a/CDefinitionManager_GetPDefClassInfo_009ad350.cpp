// CDefinitionManager::GetPDefClassInfo(unsigned long crc) -- the class-info record of a definition class by name CRC: Find in the
//   CVectorMap<unsigned long, CDefClassInfo> at +0x78 (DefClassInfo); end() -> 0, else the pair's value.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AD350, 54 bytes, `ret 4`; one call, to the non-const LowerBound 0x009B2230 (field +0x0F).
//   No retail caller calls it out of line (every E8 / E9 and dword scanned): 0x009AD580 GetPDefClassInfo(const CCharString&) and
//   0x009AFB90 expand it.
// Name (advisor kit r23, 2026-12-15): ?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z, a protected non-const member returning
//   a pointer to the nested CDefClassInfo: Ego_r.pdb 0x00B05540 and FableWin.pdb 0x03061D20 (two sets; Codex 2026-12-15 Q6). Ego_r orders it
//   after GetPDefClassInfo(const CCharString&) const 0x00B05200, as retail orders 0x009AD2E0 before 0x009AD350. Was the made-up
//   `CUnattributed_009ad350::FindMapValueAt78` on a local eight-byte-value map; LowerBound 0x009B2230 steps 0x18 (a 4-byte key plus the
//   20-byte CDefClassInfo, 0x009B2269), as the shared header's map is laid out.
// Option S thin row (plan 3 kit o04, advisor ruling on o04): retail kept this body once, as the out-of-line copy of an inline, in the object
//   that also holds 0x009AD580 GetPDefClassInfo(const CCharString&), which expands it: Ego_r.pdb .\Release\lib_definition_manager.obj
//   entries 24 (this, 0x00B05540) and 27 (0x00B058E0), FableWin.pdb .\Debug\lib_definition_manager.obj entries 54 (0x03061D20) and 53
//   (0x03061CF0); retail order 0x009AD350 then 0x009AD580 in the same CDefinitionManager run. The owner unit below emits this function as a
//   pick-any COMDAT identical to the landed body (comdat_cmp; LEAFEQ v HEAD), so the row has no code of its own and no helper. 0x009AD2E0
//   (the const overload) emits no copy; 0x009AFB90 LoadBinaryDefinitions emits the same COMDAT from engine/CDefinitionManager.h
//   (FABLE_RETAIL_CDEFINITIONMANAGER_GETPDEFCLASSINFO_INLINE). Edits go to the owner.
// Leaf: ?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@K@Z
// Flags: /O2 /Oy /W3
#include "../src/compiled/00/9a/CDefinitionManager_GetPDefClassInfo_009ad580.cpp"
