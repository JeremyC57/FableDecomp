// CTCTargetingSpirit::OnInitialActivate() -- the base targeting activation, then take the maximum targeting distance from the owner's targeting sub-def (its per-type distance map entry for TARGETING_MELEE, 0 when absent)
// Leaf: ?OnInitialActivate@CTCTargetingSpirit@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F98E0, length 114 bytes (padded row 128); CTCTargetingSpirit vtable 0x012419A4 slot 6
// ("vfunc_6" on CTC classes is CTCBase::OnInitialActivate).
// Callees: CTCTargetingBase::OnInitialActivate @ 0x007F59C0, CDefClassBase::GetSubDef<CTargetingDef> @ 0x007EA960 (owner def +0x70; the body is
// the shared one of engine/CDefinitionManager.h, in sight as in retail: the def pointer's address is not captured by the call),
// std::map<ETargetingType, float>'s find @ 0x007F9830 (iterator returned through the hidden pointer), the def's virtual slot 1 (Delete).
// Constant 0.0f @ 0x0122DEDC.
// Layout: engine/CTCTargetingSpirit.h (MaxTargetingDistance +0x38), engine/CTargetingDef.h (TargetingRanges +0x74, inline GetTargetingRange).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CTARGETINGDEF_RELEASE_SIZE_BODY   // homes 0x004D6954 / 0x004D9947
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE   // nfb21 (DEF64): the STLport const member-template find (0x007F9830 self, longfind1)
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/ETargetingType.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingSpirit.h"

void CTCTargetingSpirit::OnInitialActivate()
{
    CTCTargetingBase::OnInitialActivate();
    CDefPointer<const CTargetingDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    MaxTargetingDistance = def->GetTargetingRange(TARGETING_MELEE);
}
