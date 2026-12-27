// CReadableDef::Copy(const CDefClassBase* other) -- copy every member of another CReadableDef
// Leaf: ?Copy@CReadableDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E00A3.
// Name: slot 19 of the class table 0x0123E9F4; FableWin.pdb 0x01B98B61 (one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREADABLEDEF_ALLOC
#define FABLE_RETAIL_CREADABLEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CREADABLEDEF_USEINFO_PASS24
#include "fable_string.h"
#include "engine/CReadableDef.h"
#pragma optimize("s", on)

void CReadableDef::Copy(const CDefClassBase* other)
{
    const CReadableDef& source = *(const CReadableDef*)other;
    CDefClassBase::operator=(source);
    UseInfoDisplay = source.UseInfoDisplay;
}
