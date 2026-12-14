// Leaf: ?IsWearingClothingItem@CGameScriptInterface@@UBE_NABVCScriptThing@@ABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_WEARING
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CGameScriptInterface.h"

bool CGameScriptInterface::IsWearingClothingItem(const CScriptThing& thing,const CCharString& name) const
{
    const CThing* first=thing.GetPThing();
    if(first && !first->IsDead()) {
        const CThing* owner=thing.GetPThing();
        const CTCHeroAttachableAppearanceModifiers* mods;
        if(owner->PeekTC(&mods)) {
            long index=DefinitionManager->GetDefGlobalIndexFromName(name);
            if(index>0) return mods->IsWearingAppearanceModifier(index,APPEARANCE_CLOTHING);
        }
    }
    return false;
}
