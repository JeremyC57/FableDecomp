// CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags(long flags, EHeroAttachableAppearanceModifierType type) const -- the def indices of the worn modifiers of one type whose appearance-modifier def covers any of the given body-area flags
// Leaf: ?GetAppearanceModifierListWithCoversBodyAreaFlags@CTCHeroAttachableAppearanceModifiers@@QBE?AV?$list@JV?$allocator@J@std@@@std@@JW4EHeroAttachableAppearanceModifierType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00706B50, 315 bytes, __fastcall, hidden list<long> result first, `ret 0Ch`.
// PDB: ?GetAppearanceModifierListWithCoversBodyAreaFlags@CTCHeroAttachableAppearanceModifiers@@QBE?AV?$list@JV?$allocator@J
//   @std@@@std@@JW4EHeroAtta... (catalog "FilterAbilityClasses_ByFlags" was descriptive). Callers: CTCInventoryClothing
//   0x005B3F61 and CCreatureActionWearGameObject::PerformAction 0x008461FC (type 2).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport list nodes), CTCBase::GetDefinitionManager 0x006869D0,
//   CDefinitionManager::GetDef<CThingObjectDef> 0x0042B040, CDefClassBase::GetSubDef<CAppearanceModifierDef> 0x0057FF92,
//   the defs' slot 1 (Destroy, the CDefPointer release), list<long>::_M_insert_dispatch(iterator, const_iterator,
//   const_iterator, const __false_type&) 0x005794C3 (the copy constructor of the returned list).
// Layout: engine/CTCHeroAttachableAppearanceModifiers.h (retail AppearanceModifiers +0x30); CAppearanceModifierDef CoversBodyAreaFlags +0x40.
// Shape: a local STLport list filled by push_back, returned by copy (list(const list&) -> insert(begin(), first, last),
//   its __false_type homed in the dead `type` slot), then destroyed (clear + free the head).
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
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_DECL_PASS33   // the copy calls 0x005794C3
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CTextureReplacementDef.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"

std::list<long> CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags(long flags, EHeroAttachableAppearanceModifierType type) const
{
    const std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
    std::list<long> result;
    for (std::vector<CModifierEntry>::const_iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        CDefPointer<const CThingObjectDef> thing_def;
        CDefPointer<const CAppearanceModifierDef> modifier_def;
        if (GetDefinitionManager().GetDef(it->DefIndex, &thing_def) && thing_def->GetSubDef(&modifier_def)
            && (modifier_def->CoversBodyAreaFlags & flags))
            result.push_back(it->DefIndex);
    }
    return result;
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
