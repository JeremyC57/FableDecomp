// CTCDExperienceOrb::Construct(const C3DVector& position) -- physics at the position with the default axes, then the graphic of the appearance definition for the
//   graphic component
// Leaf: ?Construct@CTCDExperienceOrb@@AAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00779D20, 239 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CDefinitionManager::GetPDefFromGlobalIndex 0x009ADA10, in GetSubDef<CAppearanceDef> 0x0042B0A2.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CAPPEARANCEDEF_COMPLETE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAPPEARANCEDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCDEXPERIENCEORB_CONSTRUCT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETMAINGRAPHIC
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FORCERESEND
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAppearanceDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CThing.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCDExperienceOrb.h"

void CTCDExperienceOrb::Construct(const C3DVector& position)
{
    GetParentThing().GetPhysicsTC()->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
    CThing& thing = GetParentThing();
    NGraphicAppearance::CTCGraphicAppearance* appearance = thing.GetTCGraphicAppearance();
    CDefPointer<const CAppearanceDef> def;
    thing.GetPBaseDef()->GetSubDef(&def);
    if (appearance) {
        appearance->SetMainGraphic(def->Graphic);
        appearance->SetForceResendEveryRenderFrame(true);
    }
}
