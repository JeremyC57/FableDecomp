// Leaf: ??0CEventHitBase@NEntityEvents@@QAE@ABVCHitParameters@@@Z
// 
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_DAMAGEMAP
#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS
#define FABLE_RETAIL_CHITPARAMETERS_COPY_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_SETWEAPON
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTBASE_INLINE_DTOR
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_CTOR
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_GETLIFETIME
#define FABLE_RETAIL_NENTITYEVENTS_CEVENTHITBASE_ISFLOURISH
#include "fable_compiler.h"
#include <stddef.h>
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CMaterialDef.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CHitParameters.h"
#pragma optimize("s", on)   // 0x0057A502, the deleting destructor of CEventBase, ends in `pop ecx`
#include "engine/NEntityEvents_CEventHitBase.h"
#pragma optimize("", on)
#include "engine/NThingShot_CTCShotDefinitionBase.h"

NEntityEvents::CEventHitBase::CEventHitBase(const CHitParameters& hit_params)
{
    PHitParams.Reset(new CHitParameters(hit_params));
    do {
        if (!PHitParams->IsShotStrike())
            break;
        const CThing* shot_thing = PHitParams->GetPWeapon();   // +0x58; a hit by a shot names the shot as the weapon
        if (!shot_thing || shot_thing->IsDead() || !shot_thing->HasTC(TCI_SHOT_DEFINITION))
            break;
        NThingShot::CTCShotDefinitionBase& shot = (NThingShot::CTCShotDefinitionBase&)shot_thing->GetTC(TCI_SHOT_DEFINITION);
        CThing* weapon = shot.GetPWeapon();
        if (weapon && !weapon->IsDead())
            PHitParams->SetWeapon(*shot.GetPWeapon());
    } while (0);
}

// 0x00811BE0, in the unit of the constructor: the deleting destructor 0x00811C30 has it expanded.
NEntityEvents::CEventHitBase::~CEventHitBase()
{
}
