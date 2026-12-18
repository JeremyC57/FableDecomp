// Leaf: ?NotifyEntryUpdated@CBankFile@@MAEXKKABV?$CArray@D@@@Z
// CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, const CArray<char>&) -- the base class's empty notification hook (`ret 0Ch`)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBC10, 3 bytes; Ego_r.pdb / FableWin.pdb ?NotifyEntryUpdated@CBankFile@@MAEXKKABV?$CArray@D@@@Z
// (protected virtual, declared by engine/CBankFile.h under FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS; derived banks override it).
// Header port (kit P2_BF_1): was the free `__stdcall CBankFile_NotifyEntryUpdated(int, int, int)` stand-in (same three stack words).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFile.h"

void CBankFile::NotifyEntryUpdated(unsigned long, unsigned long, const CArray<char>&)
{
}
