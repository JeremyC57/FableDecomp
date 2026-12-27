// CTCDExplosion::Construct(const C3DVector& position) -- the physics component of the thing gets physics parameters of the position and the default axes (up is Z,
//   forward is Y)
// Leaf: ?Construct@CTCDExplosion@@AAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080C250, 127 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Class: only the two functions CTCDExplosion::Create, 0x0080C460 and 0x0080C500, call it.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCDEXPLOSION_CONSTRUCT
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCDExplosion.h"

void CTCDExplosion::Construct(const C3DVector& position)
{
    GetParentThing().GetPhysicsTC()->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
}
