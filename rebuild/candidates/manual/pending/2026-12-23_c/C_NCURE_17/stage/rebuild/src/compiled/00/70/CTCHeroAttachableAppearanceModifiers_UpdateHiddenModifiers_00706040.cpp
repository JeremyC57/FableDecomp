// Leaf: ?UpdateHiddenModifiers@CTCHeroAttachableAppearanceModifiers@@AAEXXZ
// CTCHeroAttachableAppearanceModifiers::UpdateHiddenModifiers() -- marks every modifier visible, then hides any lower-layer modifier whose hide mask overlaps a visible higher-layer modifier
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29                             // CModifierEntry and the layers of engine/CTCHeroAttachableAppearanceModifiers.h
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ONCREATE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE                  // GetDef<T> as a plain inline body: retail expands it here
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY               // homes 0x00485033 / 0x0048550C
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
// The definition lookup 0x0057FF92 with the text and the settings of its own row; a strong definition there, as at HEAD here.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> bool CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const CAppearanceModifierDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CAppearanceModifierDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

void CTCHeroAttachableAppearanceModifiers::UpdateHiddenModifiers()
{
    for (int layer = 0; layer < NO_OF_APPEARANCE_MODIFIER_TYPES; ++layer) {
        std::vector<CModifierEntry>& v = AppearanceModifiers[layer];
        for (std::vector<CModifierEntry>::iterator e = v.begin(); e != v.end(); ++e)
            e->Rendered = true;
    }
    for (int i = NO_OF_APPEARANCE_MODIFIER_TYPES - 1; i > 0; --i) {
        std::vector<CModifierEntry>& upper = AppearanceModifiers[i];
        for (std::vector<CModifierEntry>::iterator e = upper.begin(); e != upper.end(); ++e) {
            CDefPointer<const CThingObjectDef> def;
            CDefPointer<const CAppearanceModifierDef> mod;
            if (!e->Rendered)
                continue;
            if (!GetDefinitionManager().GetDef(e->DefIndex, &def))
                continue;
            if (def->GetSubDef(&mod)) {
                unsigned long mask = mod->CoversBodyAreaFlags;
                for (int j = i - 1; j >= 0; --j) {
                    std::vector<CModifierEntry>& lower = AppearanceModifiers[j];
                    for (std::vector<CModifierEntry>::iterator l = lower.begin(); l != lower.end(); ++l) {
                        CDefPointer<const CThingObjectDef> ldef;
                        CDefPointer<const CAppearanceModifierDef> lmod;
                        if (!GetDefinitionManager().GetDef(l->DefIndex, &ldef))
                            continue;
                        if (ldef->GetSubDef(&lmod) && (lmod->CoversBodyAreaFlags & mask))
                            l->Rendered = false;
                    }
                }
            }
        }
    }
}

// Copies: VC7.1 writes the pick-any copies (??_G, templates) at the END of the TU, in the optimize mode that holds there. Retail's
// CDefinitionManager::GetDef<CThingObjectDef> (0x0042B040) and CDefPointer<const CAppearanceModifierDef>::SetDynamicCast (0x00592E9E) are size-mode bodies, so the size mode is switched on after the row's own code.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
