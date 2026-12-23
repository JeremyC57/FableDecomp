// CThingCreatureBase::SetActionForMelee(const CCreatureAbilityDef&) -- slot 72 (+0x120), protected: the base class sets no action and returns false; the derived creatures override it.
// Leaf: ?SetActionForMelee@CThingCreatureBase@@MAE_NABVCCreatureAbilityDef@@@Z
// Name: FableWin.pdb (one PDB) has this exact spelling. Called by CThingCreatureBase::UseAbility 0x00665510 through the vftable.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
bool CThingCreatureBase::SetActionForMelee(const CCreatureAbilityDef&) { return false; }
