// CGameScriptInterface::IsWearingClothingItem(const CScriptThing& thing, const CCharString& defName) const -- whether the live thing's appearance-modifier component (kind 0x5e) wears the named clothing definition
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0089B2B0, length 123 bytes.
// Callees: the script thing's slot 11 (+0x2c, called twice), the const component-map LowerBound @ 0x004365B0,
//          CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410,
//          CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier @ 0x00706000 (mode 2).
// Shape: the alive test is an inline helper with its own GetThing call; the component is read before the name lookup.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0059fc17/respell/0089b2b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
