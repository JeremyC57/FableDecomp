// CTCTargetingBase::OnInitialActivate() -- looks up the targeting definition in the definition of the owner
// Leaf: ?OnInitialActivate@CTCTargetingBase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F59C0, 44 bytes; slot 6 of the class table 0x01271E74 of CTCTargetingBase and of the tables of the classes derived from it.
// Name: Ego_r.pdb, FableWin.pdb and the class table (was CTCTargetingAI's).
// Callee: CDefClassBase::GetSubDef<CTargetingDef> 0x007EA960.
// Shape: the owner's definition (CThing +0x70) comes as a copy of its pointer, which is released behind the call.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingBase.h"

void CTCTargetingBase::OnInitialActivate()
{
    ParentThing->GetPBaseDef()->GetSubDef(&PTargetingDef);
}
