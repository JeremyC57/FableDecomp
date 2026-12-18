// Leaf: ?NotifyBankSize@CBankFile@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// CBankFile::NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&) -- the base class's empty notification hook (`ret 8`)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBBF0, 3 bytes; Ego_r.pdb / FableWin.pdb ?NotifyBankSize@CBankFile@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// (protected virtual, declared by engine/CBankFile.h under FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS; derived banks override it).
// Header port (kit P2_BF_1): was the free `__stdcall CBankFile_NotifyBankSize(int, int)` stand-in (same two stack words).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CBankFile.h"

void CBankFile::NotifyBankSize(unsigned long, const CArray<CBankFileDataTypeCount>&)
{
}
