// CGameScriptInterface::IsWearingHairstyle(CScriptThing& thing, const CCharString& defName) const -- whether the valid thing's appearance-modifier component (kind 0x5e) wears the named hairstyle definition (mode 0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0089B530, length 117 bytes.
// Callees: the script thing's slot 75 (+0x12c, IsValid), slot 11 (+0x2c), the const component-map LowerBound @ 0x004365B0,
//          CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410,
//          CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier @ 0x00706000 (mode 0).
// Leaf: ?IsWearingHairstyle@CGameScriptInterface@@UBE_NAAVCScriptThing@@ABVCCharString@@@Z
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_WEARING
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CScriptThing.h"

bool CGameScriptInterface::IsWearingHairstyle(CScriptThing& thing, const CCharString& defName) const
{
    if (thing.IsAlive()) {
        const CTCHeroAttachableAppearanceModifiers* modifiers;
        if (((const CThing*)thing.GetPThing())->PeekTC(TCI_HERO_ATTACHABLE_APPEARANCE_MODIFIERS, &modifiers)) {
            long defIndex = DefinitionManager->GetDefGlobalIndexFromName(defName);
            if (defIndex > 0)
                return modifiers->IsWearingAppearanceModifier(defIndex, (EHeroAttachableAppearanceModifierType)0);
        }
    }
    return false;
}
