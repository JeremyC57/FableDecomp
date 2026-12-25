// Leaf: ?IsToFaceTarget@CCreatureAction_DragonFlight@@UBE_NXZ
// CCreatureAction_DragonFlight::IsToFaceTarget() const -- returns FaceTarget (+0x114)
// Retail: Fable.exe @ 0x008F55F0, 7 bytes.
// Class (account C, 2026-12-25): the shared headers in place of the method class of its own; the name is the one of Ego_r.pdb and FableWin.pdb, slot 73 of table 0x01288544.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_DRAGONFLIGHT_VIRTUAL_MODEL
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonFlight.h"
bool CCreatureAction_DragonFlight::IsToFaceTarget() const
{
    return FaceTarget;
}
