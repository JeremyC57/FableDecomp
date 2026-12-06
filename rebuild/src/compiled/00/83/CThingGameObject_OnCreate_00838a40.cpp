// CThingGameObject::OnCreate() -- CThingPhysical::OnCreate, then clear the thing stood on and the four hit / combo flags
// Leaf: ?OnCreate@CThingGameObject@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00838A40, length 94 bytes (plain `ret`). Vftables CThingGameObject 0x01244F7C slot 8.
// Agent BEH21 (2026-12-06, T3 nf305's port, the 0x00838A40 OnCreate group): self QAE -> Ego_r.pdb + FableWin.pdb
// ?OnCreate@CThingGameObject@@MAE_NXZ (protected virtual) on engine/CThingGameObject.h _OVERRIDES; calls ?OnCreate@CThingPhysical@@MAE_NXZ
// 0x006A4D20 (its self; was QAE) through engine/CThingPhysical.h _OVERRIDES. The pointer reset is `PThingStandingOn = NULL` through
// CIntelligentPointer<CThing>'s converting ctor (base ctor 0x00A01B10, vftable 0x01238C6C, SetPItem 0x00A01B90) and the inline ASSIGN
// operator= (GetPItem 0x00A01B50, SetPItem); the four bitfields (+0xC8, `and byte ptr [esi+0C8h],0F0h`) clear after it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#include "fable_string.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThingGameObject.h"

bool CThingGameObject::OnCreate()
{
    if (CThingPhysical::OnCreate()) {
        PThingStandingOn = CIntelligentPointer<CThing>(0);
        AddToComboMultiplierOnHit = false;
        AddToComboMultiplierOnHitOverrideSet = false;
        GiveHeroStatChangesOnBeingHit = false;
        GiveHeroStatChangesOnBeingHitOverrideSet = false;
        return true;
    }
    return false;
}
