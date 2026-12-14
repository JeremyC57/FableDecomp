// Leaf: ?GetDisplayName@CRegion@@QBEABVCCharString@@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CRegion.h"

const CCharString& CRegion::GetDisplayName() const
{
    if (DisplayName != "")
        return DisplayName;
    return Name;
}
