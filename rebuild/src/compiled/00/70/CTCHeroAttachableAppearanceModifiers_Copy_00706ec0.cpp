// CTCHeroAttachableAppearanceModifiers::Copy(const CTCBase& other) -- takes over the other component's worn modifiers, flags the change and stamps the frame
// Leaf: ?Copy@CTCHeroAttachableAppearanceModifiers@@UAEXABVCTCBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00706EC0, 46 bytes, `ret 4`; slot 12 of the class table 0x01264F0C.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callees: vector<vector<CModifierEntry> >::operator= 0x00709660, CTCBase::PeekWorld() const 0x00686A80, CWorld::GetFrame (static) 0x0049D870.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTextureReplacementDef.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

void CTCHeroAttachableAppearanceModifiers::Copy(const CTCBase& other)
{
    AppearanceModifiers = static_cast<const CTCHeroAttachableAppearanceModifiers&>(other).AppearanceModifiers;
    Changed = true;
    FrameLastChanged = PeekWorld().GetFrame();
}
