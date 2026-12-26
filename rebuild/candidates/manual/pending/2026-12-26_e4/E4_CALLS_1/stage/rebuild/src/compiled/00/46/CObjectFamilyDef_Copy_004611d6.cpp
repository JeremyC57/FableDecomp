// CObjectFamilyDef::Copy(const CDefClassBase*) -- copy another object-family def over this one
// Leaf: ?Copy@CObjectFamilyDef@@UAEXPBVCDefClassBase@@@Z
// Retail: Fable.exe @ 0x004611D6. The base assignment CParentDefClassBase::operator= 0x00431ED0, then `Objects` (+0x3C) by
//   vector<CObjectFamilyEntry>::operator= 0x004611F5.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_COBJECTFAMILYDEF_DEF_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"

void CObjectFamilyDef::Copy(const CDefClassBase* source)
{
    const CObjectFamilyDef& def = *static_cast<const CObjectFamilyDef*>(source);
    CParentDefClassBase::operator=(def);
    Objects = def.Objects;
}
