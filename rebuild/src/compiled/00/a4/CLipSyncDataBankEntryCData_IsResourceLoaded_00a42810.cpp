// CLipSyncDataBankEntry::CData::IsResourceLoaded() const -- the lip-sync data is loaded once it is built, or once its async bank read has finished
// Leaf: ?IsResourceLoaded@CData@CLipSyncDataBankEntry@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42810, 29 bytes, thiscall, plain `ret`.
// Identity: the CLipSyncDataBankEntry::CData vtable slot at 0x0129D3B4 (the only reference; CResource's IsResourceLoaded); Ego_r.pdb +
//   FableWin.pdb name sets ?IsResourceLoaded@CData@CLipSyncDataBankEntry@@UBE_NXZ.
// Callee: CBankFileAsyncData::IsFinished() const 0x009D54E0 (landed, ?IsFinished@CBankFileAsyncData@@QBE_NXZ).
// Layout: engine/CLipSyncDataBankEntry.h (Ego_r.pdb): LipSyncData +0x1c, FileData +0x24 (CCountedPointer, Data first).
// Opt-ins: the landed GFContainerSizeof<CArray<CLipSyncDataBankEntry>> row 0x00A43DF0's set, plus FABLE_RETAIL_CBANKFILEASYNCDATA_WATER for the
//   IsFinished declaration.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"

bool CLipSyncDataBankEntry::CData::IsResourceLoaded() const
{
    if (!LipSyncData.IsNull())
        return true;
    if (!FileData.IsNull() && FileData->IsFinished())
        return true;
    return false;
}
