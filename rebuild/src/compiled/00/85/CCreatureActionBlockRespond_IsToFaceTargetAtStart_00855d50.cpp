// CCreatureAction_BlockRespond::IsToFaceTargetAtStart() const -- returns FaceTargetAtStart
// Leaf: ?IsToFaceTargetAtStart@CCreatureAction_BlockRespond@@UBE_NXZ
// Retail: Fable.exe @ 0x00855D50, slot 74 of the class table 0x01276084.
// Class (account C, 2026-12-25): the shared header in place of the method class of its own; the name is the one of the three PDBs.
#define FABLE_RETAIL_VT_CCREATUREACTION_BLOCKRESPOND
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
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_VIRTUAL_MODEL
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CCREATUREACTION_BLOCKBASE_CONSTRUCTORS
#define FABLE_RETAIL_CCREATUREACTION_BLOCKRESPOND_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BlockRespond.h"
bool CCreatureAction_BlockRespond::IsToFaceTargetAtStart() const
{
    return FaceTargetAtStart;
}
