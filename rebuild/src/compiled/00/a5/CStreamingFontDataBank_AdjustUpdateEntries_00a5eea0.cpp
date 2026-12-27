// CStreamingFontDataBank::AdjustUpdateEntries() -- marks every entry of the bank for an update; returns how many refused
// Leaf: ?AdjustUpdateEntries@CStreamingFontDataBank@@MAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5EEA0, 57 bytes; slot 9 of the class table 0x0129D5CC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBankFile::EntryExists 0x009CC190, CBankFile::EntrySetUpdate 0x009CC300.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYSETUPDATE
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"

unsigned long CStreamingFontDataBank::AdjustUpdateEntries()
{
    unsigned long failed = 0;
    for (unsigned long index = 0; index < Size; ++index) {
        if (EntryExists(index) && !EntrySetUpdate(index, true))
            ++failed;
    }
    return failed;
}
