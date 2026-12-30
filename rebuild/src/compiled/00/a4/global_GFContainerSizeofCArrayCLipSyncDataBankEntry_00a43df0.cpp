// Leaf: ??$GFContainerSizeof@V?$CArray@VCLipSyncDataBankEntry@@@@@@YIKAAV?$CArray@VCLipSyncDataBankEntry@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// FableWin lib_lipsync_data_bank.obj, 03115130. Ego_d names val, total and it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#define FABLE_RETAIL_LIPSYNC_CDATA_SIZEOF_ONE
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "engine/CArray.h"

// Unit: two functions of lib_lipsync_data_bank.obj, in the order of Fable.exe: this one, CLipSyncDataBankEntry::CData::Sizeof 0x00A42AF0 (ordinary, lines
//   425-430 of the .cpp in FableWin.pdb), which the compiler expands in the row's own function. The notes on it stand in its row, which includes this file.
unsigned long CLipSyncDataBankEntry::CData::Sizeof() const
{
    unsigned long size = sizeof(*this);
    size += GFPSizeof(LipSyncData);
    size += GFPSizeof(FileData);
    return size;
}

template unsigned long FABLE_FASTCALL GFContainerSizeof(CArray<CLipSyncDataBankEntry>&);
