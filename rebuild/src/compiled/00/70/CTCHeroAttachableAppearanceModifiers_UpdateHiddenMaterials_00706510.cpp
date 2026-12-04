// Leaf: ?UpdateHiddenMaterials@CTCHeroAttachableAppearanceModifiers@@AAEXXZ
// 00706510 CTCHeroAttachableAppearanceModifiers::UpdateHiddenMaterials
#define FABLE_RETAIL_HERO_HIDDEN_MATERIALS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HIDDENMATERIALS_TYPED
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_assert.h"
#include "engine/EHeroMorphType.h"
#include "engine/CThing.h"
#include "engine/CDefClassBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CTextureReplacementDef.h"
#include "stlport/fable_map.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

// Inline-budget: the linked 162-byte CAppearanceModifierDef specialization was compiled for size with a frame pointer. Its shared template body is unchanged.
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
template<> __declspec(noinline) inline
#else
template<> inline
#endif
bool CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const CAppearanceModifierDef>* out)const
{
 const CSubDefInfo* info=GetPSubDefInfo(CAppearanceModifierDef::StatGetTypeName());
 if(info){
  CDefPointer<const CDefClassBase> def=PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
  out->SetDynamicCast(def);
  return true;
 }
 return false;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif


void CTCHeroAttachableAppearanceModifiers::UpdateHiddenMaterials()
{
    HiddenMaterialNames.clear();
    for (long type = 0; type < NO_OF_APPEARANCE_MODIFIER_TYPES; ++type) {
        std::vector<CModifierEntry>& list = AppearanceModifiers[type];
        for (std::vector<CModifierEntry>::iterator entry = list.begin(); entry != list.end(); ++entry) {
            const long index = entry->DefIndex;
            CDefPointer<const CDefClassBase> object;
            const CGameDefinitionManager& definitions = GetDefinitionManager();
            if (index > 0) {
                CDefPointer<const CDefClassBase> result = definitions.GetPDefFromGlobalIndex(index);
                object = result;
            }
            CDefPointer<const CAppearanceModifierDef> modifier;
            object->GetSubDef(&modifier);
            const CAppearanceModifierDef* def = modifier.Get();
            for (std::vector<CCharString>::const_iterator name = def->HideMaterials.begin(); name != def->HideMaterials.end(); ++name)
                HiddenMaterialNames.insert(*name);
        }
    }
}
