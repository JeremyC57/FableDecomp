// CThingTrackNode::UpdateFacingDirection() -- face the node along its track: the direction to the next node (or on from the previous one), turned by Rotate(0, 0.25) and normalised when non-zero; side = (Y, -X, 0) normalised, up = side x direction normalised, and the physics TC's right-handed set becomes (up, direction)
// Grade: RELOCATION_MATCH (B13A run 2, stock flags)
// Shape: FableWin 0x027FEE40 statement for statement: GetNextNode() / GetPreviousNode() / GetPhysicsTC() accessors (the GetNextNode
//   result is kept in ebx across the PeekPos call as retail 0x00837227 does; a raw NextNode read is reloaded) and
//   `right = forward.CrossWithUp()` (FableWin calls ?CrossWithUp@C3DVector@@QBE?AV1@XZ): the CrossWithUp temporary gives retail's
//   operand order in up's Z product (`fld forward.Y ; fmul right.X`, 0x00837419); the explicit (Y, -X, 0) ctor swaps it.
// Bracket: CrossWithUp's negated X as a unit (overlay opt-in FABLE_RETAIL_C3DVECTOR_CROSSWITHUP_NEG_PAREN): its PAREN tuple moves the
//   second 81-tuple scheduling region's cut one tuple earlier, so `mov edx,17Ch` issues before `fmul [0x0122DEDC]` (0x008373EC) as
//   retail (c2 region probe + scheduler replay, B13A NOTES.md). The row text has no float expression in that region to bracket.
// Leaf: ?UpdateFacingDirection@CThingTrackNode@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00837220, 716 bytes, thiscall, `ret`.
// Identity: Ego_r.pdb / FableWin.pdb ?UpdateFacingDirection@CThingTrackNode@@QAEXXZ (the catalog's matched name).
// Callees: CThing::PeekPos() const 0x006A4D00 (FableWin ?GetPos@CThing@@QBEABVC3DVector@@XZ), C3DVector::Rotate(float, float)
//   0x00A14260 (landed); CTCPhysicsBase::SetRHSet slot 75 (+0x12c). Expanded: IsNonZero (Z, Y, X; DELTA_NOTIONAL_ZERO 0x0129BA3C
//   squared at run time), three Normalise (GFFastOneOverSqrt: table 0x013CE558, 3.0f 0x0122DED4, 0.5f 0x0122F59C), the cross
//   product, the CRightHandedSet(up, forward) ctor.
// Layout: engine/CThingTrackNode.h (NextNode +0xd0, PreviousNode +0xd4), CThing::PhysicsTC +0x60.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_UPDATEFACING
#define FABLE_RETAIL_CTHINGTRACKNODE_PEEK_NEXT
#define FABLE_RETAIL_CTHINGTRACKNODE_GET_NODES
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP_NEG_PAREN
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_PAREN
#define FABLE_RETAIL_C3DVECTOR_ROTATE_ANGLES
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ZYX
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_ZYX
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingTrackNode.h"

void CThingTrackNode::UpdateFacingDirection()
{
    C3DVector forward(0.0f, 0.0f, 0.0f);
    if (GetNextNode())
        forward = GetNextNode()->PeekPos() - PeekPos();
    else if (GetPreviousNode())
        forward = PeekPos() - GetPreviousNode()->PeekPos();
    if (forward.IsNonZero())
    {
        forward.Rotate(0.0f, 0.25f);
        forward.Normalise();
        C3DVector right = forward.CrossWithUp();
        right.Normalise();
        C3DVector up = right ^ forward;
        up.Normalise();
        GetPhysicsTC()->SetRHSet(CRightHandedSet(up, forward));
    }
}