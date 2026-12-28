// CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier(long defIndex) -- take every entry of a modifier def out of the worn list of its type, flag the change and stamp the frame
// Leaf: RemoveAppearanceModifier
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706370, length 185 bytes. __fastcall, `ret 4`.
//         Ego_r.pdb: `?RemoveAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z`. Label: the catalog's
//         "AddAppearanceModifier" is its sibling (the body erases matching entries).
// Callees: CTCBase::GetDefinitionManager() const @ 0x006869D0, CDefinitionManager::GetDef<CThingObjectDef>(long, CDefPointer<const
//          T>*) const @ 0x0042B040, CDefClassBase::GetSubDef<CAppearanceModifierDef>(const T**) const @ 0x0057FF92,
//          vector<CModifierEntry>::erase(iterator) @ 0x00708600, CTCBase::PeekWorld() const @ 0x00686A80,
//          CWorld::GetWorldFrame (static) @ 0x0049D870, the defs' virtual slot 1.
// Shape: both definitions are CDefPointer locals, released by their destructors; erase 0x00708600 is a call (declaration only here).
// Layout: engine/CTCHeroAttachableAppearanceModifiers.h (retail FrameLastChanged +0x10, Changed +0x14 bit 0, AppearanceModifiers +0x30); CAppearanceModifierDef AppearanceType +0x50.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY   // the copy of GetDef<CThingObjectDef> is its home 0x0042B040
#define FABLE_RETAIL_CDEFPOINTER_CAPPEARANCEMODIFIERDEF_SETDYNAMICCAST_SIZE_BODY   // 0x00592E9E
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEMODIFIERDEF_SIZE_BODY   // the copy of GetSubDef<CAppearanceModifierDef> is its home 0x0057FF92
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_EDIT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CTextureReplacementDef.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"

void CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier(long defIndex)
{
    CDefPointer<const CThingObjectDef> thing_def;
    CDefPointer<const CAppearanceModifierDef> appearance_def;
    if (GetDefinitionManager().GetDef(defIndex, &thing_def)) {
        if (thing_def->GetSubDef(&appearance_def)) {
            std::vector<CModifierEntry>& entries = AppearanceModifiers[appearance_def->AppearanceType];
            for (std::vector<CModifierEntry>::iterator it = entries.begin(); it != entries.end(); ) {
                if (it->DefIndex == defIndex)
                    it = entries.erase(it);
                else
                    ++it;
            }
            Changed = true;
        }
    }
    FrameLastChanged = PeekWorld().GetFrame();
}
