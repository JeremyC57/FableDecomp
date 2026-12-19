// CThingGameObject::IsVulnerableToMelee() const -- the base def's IsVulnerableToMelee flag.
// Leaf: ?IsVulnerableToMelee@CThingGameObject@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00838A30: PBaseDef (+0x70) -> CThingBaseDef +0x42 bit 5 (IsVulnerableToMelee, the Ego_r.pdb bitfield
//   order of engine/CThingBaseDef.h: IsLoadableGlobal, GameStatePersisted, CanComeBetweenCameraAndObservedThing, DrawWeaponTrails,
//   DrawProjectileWeaponTrails, IsVulnerableToMelee).
// Name evidence: Ego_r.pdb 0x008136B0 + FableWin.pdb 0x027EFFE0 (debug\thing_game_object.obj) ?IsVulnerableToMelee@CThingGameObject@@QBE_NXZ,
//   in retail's CThingGameObject range (0x00838xxx). Was a stand-in on a made-up CPersistContext transferable-subcomponent view.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CPARSEDITEM
#define FABLE_RETAIL_CSTRINGPARSER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_LEVELSCRIPT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ANGLES
#define FABLE_RETAIL_C3DANGLES_CTOR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ISVULNERABLETOMELEE
#include <string.h>
#include "fable_string.h"
#include "engine/CStringParser.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CRightHandedSet.h"
#include "engine/C3DAngles.h"
#include "engine/C2DCoordI.h"
#include "engine/CWorldMap.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CThingGameObject.h"

bool CThingGameObject::IsVulnerableToMelee() const
{
    return PeekBaseDef().IsVulnerableToMelee;
}
