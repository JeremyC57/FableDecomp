// CLipSyncDataBank::PeekLipSyncInfo, retail 0x00A42830
// Leaf: ?PeekLipSyncInfo@CLipSyncDataBank@@QBEPBVCLipSyncDataBankEntry@@K@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#include "fable_string.h"
#include "engine/CLipSyncDataBank.h"

const CLipSyncDataBankEntry* CLipSyncDataBank::PeekLipSyncInfo(unsigned long index) const
{
    if (EntryExists(index))
        return &Entries[index];
    return 0;
}
