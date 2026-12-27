// CTCDCameraPoint::Construct(const C3DVector& position) -- the physics component of the thing gets physics parameters of the position and the default axes (up is
//   Z, forward is Y)
// Leaf: ?Construct@CTCDCameraPoint@@AAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E8870, 127 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Class: it stands behind CreateAdditionalTCs 0x007E8860, slot 29 of the class table 0x0123EC3C; its only caller is 0x007E8980. CTCDNavigationSeed::Construct has
//   the same bytes at 0x00778D60.
// Class table in the object: 0x0125C818 (CTCParamsPhysicsBase), the parameters on the stack.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCDCAMERAPOINT_CONSTRUCT
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCDCameraPoint.h"

void CTCDCameraPoint::Construct(const C3DVector& position)
{
    GetParentThing().GetPhysicsTC()->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
}
