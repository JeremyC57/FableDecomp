// Leaf: ?Copy@CPlayerDef@@UAEXPBVCDefClassBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CPlayerDef.h"
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif

void CPlayerDef::Copy(const CDefClassBase* other)
{
    const CPlayerDef& player = *static_cast<const CPlayerDef*>(other);
    CParentDefClassBase::operator=(player);
    CharacterDef = player.CharacterDef;
    Colour = player.Colour;
}
