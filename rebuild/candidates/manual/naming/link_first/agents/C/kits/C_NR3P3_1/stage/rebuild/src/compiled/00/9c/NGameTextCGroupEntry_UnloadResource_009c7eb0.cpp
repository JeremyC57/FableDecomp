// NGameText::CGroupEntry::UnloadResource() -- unless the entry's asynchronous bank read is still pending, drop the owner's counted resource pointer (the first word of Owner); always reports true
// Leaf: ?UnloadResource@CGroupEntry@NGameText@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C7EB0, length 54 bytes.
// Callees: CBankFileAsyncData::IsFinished() @ 0x009D54E0 (on PFileData's object), the resource's virtual slot 1 (Destroy) when its count at +4 reaches zero.
// Shape: as the landed CEmitterData::UnloadResource @ 0x00AF1440 but the pending case ALSO answers true (`je` to the shared `mov al,1`): the release is guarded by
// `!PFileData || PFileData->IsFinished()`; the release through the owner pointer with the null inside the branch and again after it. Layout: Ego_r.pdb CGroupEntry (56 bytes): the Entries CArray (16 in the PDB, 12 in retail), PFileData at retail +0x28 (PDB +0x2c), Owner at +0x30.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#include "engine/NGameText_CDataBank.h"

bool NGameText::CGroupEntry::UnloadResource()
{
    if (PFileData.Data == 0 || PFileData.Data->IsFinished())
        Owner->PGroup.Reset(0);
    return true;
}
