// Leaf: ?GetLipSyncData@CLipSyncDataBank@@QBE?AV?$CCountedPointer@VCLipSyncSampleData@@@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#define FABLE_RETAIL_LIPSYNC_GETDATA_PASS33
#include "fable_string.h"
#include "engine/CResourceList.h"
#include "engine/CLipSyncDataBank.h"

CCountedPointer<CLipSyncSampleData> CLipSyncDataBank::GetLipSyncData(unsigned long index) const
{
    CLipSyncDataBank& bank = const_cast<CLipSyncDataBank&>(*this);
    CLipSyncDataBankEntry& entry = bank.Entries[index];
    if (EntryExists(index)) {
        CLipSyncDataBankEntry& slot = bank.Entries[index];
        if (!slot.Data.Get())
            slot.BeginLoading(index, bank);
    }
    if (!entry.Data->LipSyncData.Get())
        entry.Data->BuildLipSync();
    entry.Data->TouchResource();
    return entry.Data->LipSyncData;
}
