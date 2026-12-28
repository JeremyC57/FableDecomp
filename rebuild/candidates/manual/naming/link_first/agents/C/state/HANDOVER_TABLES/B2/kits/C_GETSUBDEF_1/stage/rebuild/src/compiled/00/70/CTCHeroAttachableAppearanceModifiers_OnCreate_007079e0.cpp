// CTCHeroAttachableAppearanceModifiers::OnCreate() -- applies the creature def's initial appearance modifiers (unless already loaded) plus the horns, then uploads the change
// Leaf: ?OnCreate@CTCHeroAttachableAppearanceModifiers@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007079E0, 234 bytes; vtable 0x01264F0C slot 4 (catalogued "vfunc_4";
// slot 4 of the CTCBase vtables is OnCreate).
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815 (landed),
//          CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier(long) @ 0x00706880 (per def entry, then the
//          horns), CCharString::CCharString(const char*, long) @ 0x0099EBF0, CTCBase::GetDefinitionManager() @ 0x006869D0,
//          CDefinitionManager::GetDefGlobalIndexFromName(const CCharString&) @ 0x009AD410, ~CCharString @ 0x0099EAE0,
//          UpdateHiddenModifiers @ 0x00706040, UpdateHiddenMaterials @ 0x00706510, UpdateGraphics @ 0x007070D0,
//          NGraphicAppearance::CTCGraphicAppearance::SetAsChanged(ulong) @ 0x004BF9E0, CTCBase::PeekWorld() const
//          @ 0x00686A80, CWorld::GetWorldFrame() @ 0x0049D870 (static).
// Shape: the sub-def comes into a def handle whose destructor releases it (the def stays in edi for the loop and the null-tested release); the loop re-reads the
// vector bounds after every call. The horns go through a block-scoped CCharString in the `push ecx` frame word.
// `Changed = true` followed by the inlined UploadChangesToGraphics (the landed FrameUpdate 0x00707AD0 body) keeps
// the bit store/test pair; FrameLastChanged is stamped last.
// Model: shared classes (kit C_GETSUBDEF_1): engine/CTCHeroAttachableAppearanceModifiers.h has Fable.exe's offsets.
// Unit: the file also defines UploadChangesToGraphics 0x00707930 (FableWin.pdb: tc_hero_attachable_appearance_modifiers.cpp, lines
// 43-62 and 80-90); the row 0x00707930 includes it.
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ONCREATE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCreatureDef.h"
#include "engine/CGameDefinitionManager.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWorld.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    void SetAsChanged(unsigned long flags);          // 0x004BF9E0
};
}

void CTCHeroAttachableAppearanceModifiers::OnCreate()
{
    if (!AppearanceModifiersLoaded) {
        CDefPointer<const CCreatureDef> creature_def;
        if (GetParentThing().PeekBaseDef().GetSubDef(&creature_def)) {
            for (unsigned long i = 0; i < creature_def->InitialAppearanceModifiers.size(); ++i)
                AddAppearanceModifier(creature_def->InitialAppearanceModifiers[i]);
        }
    }
    AddAppearanceModifier(GetDefinitionManager().GetDefGlobalIndexFromName("OBJECT_HERO_HORNS"));
    Changed = true;
    UploadChangesToGraphics();
    FrameLastChanged = PeekWorld().GetFrame();
}

void CTCHeroAttachableAppearanceModifiers::UploadChangesToGraphics()
{
    if (Changed) {
        Changed = false;
        UpdateHiddenModifiers();
        UpdateHiddenMaterials();
        UpdateGraphics();
        ParentThing->GetTCGraphicAppearance()->SetAsChanged(15);
    }
}
