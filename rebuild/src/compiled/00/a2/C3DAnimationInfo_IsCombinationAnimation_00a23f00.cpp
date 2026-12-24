// C3DAnimationInfo::IsCombinationAnimation() const -- true for the three combination kinds of animation, by the entry's data type in the mesh bank
// Leaf: ?IsCombinationAnimation@C3DAnimationInfo@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A23F00, 38 bytes. Caller: CThingCreatureBase::IsAnimCombinationAnim 0x00662820.
// Name: Ego_r.pdb and FableWin.pdb.
// Callee: CBankFile::GetEntryDataType 0x009CC210, on Bank (+0x04) with Index (+0x08), through the inline CMeshDataBankEntry::GetDataType.
// Data types 7, 8 and 9 (low nibble) are the combination kinds.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#include "engine/C3DAnimationInfo.h"

bool C3DAnimationInfo::IsCombinationAnimation() const
{
    unsigned long type = GetDataType() & 0xF;
    if (type == 7 || type == 8 || type == 9)
        return true;
    return false;
}
