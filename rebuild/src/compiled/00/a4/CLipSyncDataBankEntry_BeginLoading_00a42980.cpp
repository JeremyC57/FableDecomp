// CLipSyncDataBankEntry::BeginLoading(unsigned long index, CLipSyncDataBank& bank) -- makes the data of the entry when there is none, starts the read of the whole bank entry and puts the data in the loading queue
// Leaf: ?BeginLoading@CLipSyncDataBankEntry@@AAEXKAAVCLipSyncDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42980, 253 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: operator new 0x00BFEA1A, CResource::CResource 0x009FBEC0, CBankFileAsync::GetAsyncEntry 0x009D58D0, CBankFile::GetEntryDataSize 0x009CC240,
//   CBankFileAsyncEntry::BeginReadDataAutoAlloc 0x009D6100, CCountedPointer's assignment 0x009A4440, CResourceBank::AddToLoadingQueue 0x009FC3D0.
// Unit: the functions that the class table 0x0129D3A4 of CLipSyncDataBankEntry::CData needs from this file: 0x00A42A80 and 0x00A42FB0. The constructor of CData stands in the
//   class: this function expands it, and 0x00A43580 is its copy. The compiler adds the deleting destructor 0x00A437B0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#define FABLE_RETAIL_LIPSYNC_GETDATA_PASS33
#define FABLE_RETAIL_LIPSYNC_CDATA_COMPGEN_DTOR
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileAsync.h"
#include "engine/CResource.h"
#include "engine/CResourceBank.h"
#include "engine/EThreadedFilePriority.h"
#include "engine/CLipSyncDataBank.h"
#include "engine/CBankFileAsyncEntry.h"

// The read priority of the lip-sync bank, 0x01397700; no PDB has a name for it (descriptive, as landed).
extern EThreadedFilePriority LipSyncLoadingPriority;

// 0x00A42980
void CLipSyncDataBankEntry::BeginLoading(unsigned long index, CLipSyncDataBank& bank)
{
    if (Data.IsNull()) {
        Data.Reset(new CData(*this, bank));
        CCountedPointer<CBankFileAsyncEntry> entry = bank.GetAsyncEntry(index);
        unsigned long size = bank.GetEntryDataSize(index);
        Data->FileData = entry->BeginReadDataAutoAlloc(0, size, LipSyncLoadingPriority);
        bank.ResourceBank->AddToLoadingQueue(*Data);
    }
}

// 0x00A42A80
bool CLipSyncDataBankEntry::CData::UnloadResource()
{
    if (!LipSyncData.IsNull() && LipSyncData.GetReferenceCount() == 1) {
        Owner->Data.Reset(0);
        return true;
    }
    return false;
}

// 0x00A42FB0
void CLipSyncDataBankEntry::CData::OnResourceLoaded()
{
    BuildLipSync();
}
