// CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifiersCoveringBodyArea(long bodyAreaFlags, EHeroAttachableAppearanceModifierType type) -- collect every worn modifier of the type whose appearance def covers one of the body areas (for clothing, one that shares only bit 0x100 with them stays), then take each of them off and stamp the frame
// Leaf: ?RemoveAppearanceModifiersCoveringBodyArea@CTCHeroAttachableAppearanceModifiers@@QAEXJW4EHeroAttachableAppearanceModifierType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007066A0, 345 bytes, `ret 8`.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the local list<long>), CTCBase::GetDefinitionManager() const 0x006869D0,
//   CDefinitionManager::GetDef<CThingObjectDef> 0x0042B040, CDefClassBase::GetSubDef<CAppearanceModifierDef> 0x0057FF92,
//   RemoveAppearanceModifier(long) 0x00706370, CTCBase::PeekWorld() const 0x00686A80, CWorld::GetFrame (static) 0x0049D870.
// Shape: both def pointers are declared at the top of the loop, so the failed GetDef path skips the release of the second; the list of the type is a
//   named reference.
// Layout: engine/CTCHeroAttachableAppearanceModifiers.h (retail FrameLastChanged +0x10, AppearanceModifiers +0x30); CAppearanceModifierDef CoversBodyAreaFlags +0x40.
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

void CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifiersCoveringBodyArea(long bodyAreaFlags, EHeroAttachableAppearanceModifierType type)
{
    std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
    std::list<long> to_remove;
    for (std::vector<CModifierEntry>::iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        CDefPointer<const CThingObjectDef> thing_def;
        CDefPointer<const CAppearanceModifierDef> modifier_def;
        if (GetDefinitionManager().GetDef(it->DefIndex, &thing_def)) {
            if (thing_def->GetSubDef(&modifier_def) && (modifier_def->CoversBodyAreaFlags & bodyAreaFlags)) {
                bool remove_item = true;
                if (type == APPEARANCE_CLOTHING && (bodyAreaFlags & 0x100) && (modifier_def->CoversBodyAreaFlags & 0x100)) {
                    long flags_without_moustache = bodyAreaFlags & ~0x100;
                    remove_item = (modifier_def->CoversBodyAreaFlags & flags_without_moustache) != 0;
                }
                if (remove_item)
                    to_remove.push_back(it->DefIndex);
            }
        }
    }
    for (std::list<long>::iterator it = to_remove.begin(); it != to_remove.end(); ++it)
        RemoveAppearanceModifier(*it);
    FrameLastChanged = PeekWorld().GetFrame();
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
