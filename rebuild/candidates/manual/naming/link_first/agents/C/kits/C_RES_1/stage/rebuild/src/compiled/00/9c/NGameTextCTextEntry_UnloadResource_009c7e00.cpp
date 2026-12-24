// NGameText::CTextEntry::UnloadResource() -- unless the entry's asynchronous bank read is still pending, let the owning bank entry drop its counted text entry; always reports true
// Leaf: ?UnloadResource@CTextEntry@NGameText@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C7E00, length 64 bytes.
// Identity: slot 2 of NGameText::CTextEntry's vftable 0x0129B4A4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
// Callees: CBankFileAsyncData::IsFinished() @ 0x009D54E0, the text entry's virtual slot 1 (Delete) when its count at +4 reaches zero.
// Shape: as CEmitterData::UnloadResource @ 0x00AF1440, but the pending case ALSO answers true (`je` to the shared `mov al,1`).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
bool NGameText::CTextEntry::UnloadResource()
{
    if (PFileData.IsNull() || PFileData->IsFinished())
        Owner->Unload();
    return true;
}
