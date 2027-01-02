// CMeshDataBank::NotifyEntryUpdated(unsigned long a, unsigned long index, const CArray<char>& data) -- when the index is within the entry vector (+0x380) and that entry exists: the entry reloads (its slot 3) and this bank's slot 21 (+0x54) is told (a, index, data); otherwise slot 12 (+0x30) is told the same
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A243B0, length 96 bytes.
// Leaf: ?NotifyEntryUpdated@CMeshDataBank@@MAEXKKABV?$CArray@D@@@Z
// Shape: `this` in esi, the index in edi, the two arms each reload the other arguments and push them right to left, `ret 0Ch`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_VT_CMESHDATABANK                  // every override with its access of both PDBs and its slot of table 0x0129CE94
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANKENTRY_BANK_FRIEND
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD            // CMeshDataBankEntry with Sizeof (slot 2) and Reset (slot 3)
#include "fable_string.h"
#include "engine/CMeshDataBank.h"
#include "engine/CMeshDataBankEntry.h"

void CMeshDataBank::NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data)
{
    CMeshDataBankEntry* entry = index < MeshesAndAnimations.size() ? MeshesAndAnimations[index] : 0;
    if (entry) {
        entry->Reset();
        InitialiseEntry(type, index, data);
    } else {
        NotifyEntryAdded(type, index, data);
    }
}
