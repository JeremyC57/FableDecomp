// CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation* info) const -- the building's display bar: the colour of the owning
//   player's definition, or opaque black without a valid player; the bar shows the health fraction, limited to 0..1; the result is false
// Leaf: ?DrawGetThingDisplayInformation@CThingBuilding@@UBE_NPAVCThingDrawInformation@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082D1D0, 187 bytes (+5 int3). `ret 4`, bool in al. CThingBuilding class table 0x0124509C slot 34 (+0x88).
// Name: Ego_r.pdb and FableWin.pdb. The creature twin is 0x00830CB0 (which also tests PlayerNumber and uses 0.7).
// Callees: CThing::PeekPlayerManager() 0x004C79F0, CPlayerManager::GetPlayer(long) const 0x00449910, CInitBaseClass::IsValid() 0x0099A330,
//   CThingPhysical::GetHealthPercentage() 0x006A4E40; the player definition's Release through its class table, slot 1.
// Layout: CThing PlayerNumber +0x90; CPlayer PlayerDef +0x21C; CPlayerDef Colour +0x40.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#define FABLE_RETAIL_CPLAYERMANAGER
#include "fable_string.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingDrawInformation.h"
#include "engine/CPlayerDef.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"

bool CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation* info) const
{
    CRGBColour colour;
    const CPlayer& player = PeekPlayerManager().GetPlayer(PlayerNumber);
    if (player.IsValid() == true) {
        CDefPointer<const CPlayerDef> def(player.PlayerDef);
        colour = def->Colour;
    } else {
        colour = CRGBColour(0, 0, 0, 255);
    }
    float health = GetHealthPercentage();
    info->BarPercentage = health;
    if (health < 0.0f)
        info->BarPercentage = 0.0f;
    else if (health > 1.0f)
        info->BarPercentage = 1.0f;
    info->Colour = colour;
    info->BarOn = true;
    info->RelativeSize = 1.0f;
    return false;
}
