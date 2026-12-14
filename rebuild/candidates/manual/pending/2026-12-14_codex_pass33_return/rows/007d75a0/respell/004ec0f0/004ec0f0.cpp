// Leaf: ?Copy@CCardDef@@UAEXPBVCDefClassBase@@@Z
// Flags: /O1 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCardDef.h"

void CCardDef::Copy(const CDefClassBase* definition)
{
    const CCardDef& other=*static_cast<const CCardDef*>(definition);
    CParentDefClassBase::operator=(other);
    CardName=other.CardName;
    CardVal=other.CardVal;
}
