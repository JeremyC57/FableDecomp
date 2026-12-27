// CThingBuilding::DrawGetThingDisplayInformation(CThingDrawInformation* info) const -- fill the information shown at a building: the colour of the owning player's definition when that player is valid, else opaque black, and the building's health as the bar, held between 0 and 1. Returns false: no text.
// Leaf: ?DrawGetThingDisplayInformation@CThingBuilding@@UBE_NPAVCThingDrawInformation@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082D1D0, 187 bytes (+5 int3). `ret 4`, bool in al. Slot 34 (+0x88) of the class table 0x0124509C.
// Name: both PDBs, `?DrawGetThingDisplayInformation@CThingBuilding@@UBE_NPAVCThingDrawInformation@@@Z`; the same function of CThingAICreature is
//   0x00830CB0, which also tests PlayerNumber.
// Callees: CThing::PeekPlayerManager() const 0x004C79F0, CPlayerManager::GetPlayer(long) const 0x00449910, CInitBaseClass::IsValid() const
//   0x0099A330, CDefClassBase slot 1 (delete), CThingPhysical::GetHealthPercentage() const 0x006A4E40. Floats: 0.0f @ 0x0122DEDC, 1.0f @
//   0x0122DED8.
// Shape: the local colour is the definition's four-byte colour copied whole (kept in esi) or the frame record of opaque black; the 1.0f
//   constant is shared by the scale store and the clamp (edx); the copy of the definition pointer adds a reference under a null test and
//   releases through a register decrement without one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTHINGBUILDING_VSLOTS
#define FABLE_RETAIL_CTHINGBUILDING_OVERRIDES
#define FABLE_RETAIL_CTHINGBUILDING_CTOR
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_CREATECHARACTER
#define FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#define FABLE_RETAIL_CTHINGPHYSICAL_DEBUGDRAW_PASS24
#include "fable_string.h"
#include "engine/CThingBuilding.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerDef.h"
#include "engine/CPlayerManager.h"
#include "engine/CThingDrawInformation.h"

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
