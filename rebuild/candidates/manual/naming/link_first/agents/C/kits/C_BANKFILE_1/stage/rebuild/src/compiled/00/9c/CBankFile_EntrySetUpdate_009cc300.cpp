// CBankFile::EntrySetUpdate(unsigned long index, bool update) -- sets the update mark of an entry; returns the old one, false for an entry that does not exist
// Leaf: ?EntrySetUpdate@CBankFile@@QAE_NK_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC300, 75 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Only caller: CStreamingFontDataBank::AdjustUpdateEntries 0x00A5EEA0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_ENTRYSETUPDATE
#include "fable_string.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileEntryUpdateData.h"

bool CBankFile::EntrySetUpdate(unsigned long index, bool update)
{
    if (index < RuntimeData.size() && RuntimeData[index].Valid) {
        bool old = UpdateData[index]->RequiresUpdate;
        UpdateData[index]->RequiresUpdate = update;
        return old;
    }
    return false;
}
