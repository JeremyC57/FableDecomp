// Leaf: ?NotifyEntryAdded@CBankFile@@MAEXKKABV?$CArray@D@@@Z
// CBankFile::NotifyEntryAdded(unsigned long, unsigned long, const CArray<char>&) -- the base bank's empty notification hook (`ret 0Ch`).
// NF556 (2026-11-30): onto engine/CBankFile.h (protected virtual, line 128), as the landed sibling 0x009CBC30 NotifyEntryRemoved. Was the free
//   __stdcall stand-in CBankFile_NotifyEntryAdded. Identity: the landed CStreamingFontDataBank::NotifyEntryAdded 0x00A5F430 calls the base
//   member explicitly (`CBankFile::NotifyEntryAdded(type, index, data)`) at 0x009CBC20 and the table binds the PDB spelling there (witness
//   0x00A5F430); retail's `ret 0Ch` pops the three arguments (Ego_r.pdb / FableWin.pdb ?NotifyEntryAdded@CBankFile@@MAEXKKABV?$CArray@D@@@Z).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFile.h"
void CBankFile::NotifyEntryAdded(unsigned long arg0, unsigned long arg1, const CArray<char>& arg2)
{}
