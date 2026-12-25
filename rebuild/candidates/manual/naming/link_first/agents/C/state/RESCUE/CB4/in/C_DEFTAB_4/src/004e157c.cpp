// CCarriedReadableDef::Copy(const CDefClassBase* other) -- copy every member of another CCarriedReadableDef
// Leaf: ?Copy@CCarriedReadableDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E157C.
// Name: slot 19 of the class table 0x0123DB94; FableWin.pdb 0x01BBC180 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCARRIEDREADABLEDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CCarriedReadableDef.h"
#pragma optimize("s", on)

void CCarriedReadableDef::Copy(const CDefClassBase* other)
{
    const CCarriedReadableDef& source = *(const CCarriedReadableDef*)other;
    CDefClassBase::operator=(source);
    TitleTextTag_TablePos = source.TitleTextTag_TablePos;
    BodyTextTag_TablePos = source.BodyTextTag_TablePos;
}
