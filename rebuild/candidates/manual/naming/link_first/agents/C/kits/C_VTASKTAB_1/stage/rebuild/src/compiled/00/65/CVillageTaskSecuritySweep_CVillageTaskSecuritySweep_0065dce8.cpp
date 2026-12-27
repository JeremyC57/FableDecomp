// CVillageTaskSecuritySweep::CVillageTaskSecuritySweep(const C3DVector&, float, const C3DVector&, float) -- no creature assigned, the place and the direction of the sweep, valid
// Leaf: ??0CVillageTaskSecuritySweep@@QAE@ABVC3DVector@@M0M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065DCE8, 98 bytes, `ret 10h`. Class table 0x0125A868 (nine slots).
// Callees: CBaseObject::CBaseObject 0x0099A380, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10; the table of
//   CIntelligentPointer<const CThing> is 0x01237F1C.
// The object also holds the implicit destructor in the deleting destructor 0x0065DD4A.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#define FABLE_RETAIL_CVILLAGETASK_IMPLICIT_DTORS
#define FABLE_RETAIL_CARRY_CRATE_CTOR_PASS33   // CVillageTaskBase: the constructor and the destructor in the class
#include "engine/CThing.h"
#include "engine/CVillageTaskSecuritySweep.h"

CVillageTaskSecuritySweep::CVillageTaskSecuritySweep(const C3DVector& position, float radius, const C3DVector& look_towards, float angle)
    : PositionToGoTo(position), RadiusAroundThePositionToStay(radius), PositionToLookTowards(look_towards), AngleToLookTowards(angle),
      HasBecomeInvalid(false)
{
}
#pragma optimize("", on)   // the deleting destructor of CIntelligentPointer<const CThing> is speed code (0x0048A4F0)
