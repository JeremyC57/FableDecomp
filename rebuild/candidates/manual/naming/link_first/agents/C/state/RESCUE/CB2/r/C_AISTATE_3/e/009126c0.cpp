// CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase() -- default constructor.
// Leaf: ??0CAIStateGroup_FlyingThingBase@@QAE@XZ
// NF472: the // Leaf: line added (comment only; the object and the graded function are unchanged) -- this row now owns the thin row 0x00913490
//   (??_GCAIStateGroup_FlyingThingBase@@UAEPAXI@Z, emitted here byte- and relocation-equal to retail), and s_unit_check needs an owner's full leaf.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009126C0, length 57 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 and CCharString::CCharString() @ 0x0099E4B0, both reached through the
// INLINED CAIStateGroupBase constructor (base CBase ctor, CAIStateGroupBase vtable 0x01288C60, then the Name
// member at +0x0c -- the same three steps as the out-of-line copy @ 0x008FD255). Own vtable 0x0128F9BC =
// CAIStateGroup_FlyingThingBase (rtti-vtables.tsv).
//
// Shape: after the inlined base constructor the derived vtable is stored and the four float members are initialised in declaration order:
// MinHeightToKeepAboveGround = 0, MinHeightToKeepAboveGroundInFlight = 2.0f, MaxHeightAboveGround = 10.0f, FlightRange = 10.0f. The retail
// scheduler hoists the shared 10.0f constant (one `mov eax` for +0x1c/+0x20) above the vtable store.
// Classes: engine/CAIStateGroupBase.h and engine/CAIStateGroup_FlyingThingBase.h (Ego_r.pdb members). The base's constructor and destructor are
//   the compiler's own (both PDBs declare none), so the class tables 0x0128F9BC and 0x01288C60 come out with all 14 slots.
// Unit (account C, 2026-12-27): this object also writes the base's class table 0x01288C60, whose slot 0 needs a copy of ??_GCAIStateGroupBase@@UAEPAXI@Z (home 0x008FD29B).
//   Fable.exe built that function for size and this constructor for speed, so the class definitions stand under the size option and the constructor does not.
#pragma optimize("s", on)   // the base class: Fable.exe has its deleting destructor 0x008FD29B once, 28 bytes, built for size (`pop ecx` after the delete call, not `add esp,4`)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS          // the whole class table
#define FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#include "engine/CAIStateGroup_FlyingThingBase.h"

namespace {
// Fidelity: scaffolding, not retail; unused: the same class as in the unit of 0x008FD255, so that the compiler writes the base's deleting destructor with a call of 0x008FD288, as Fable.exe has it
class __declspec(novtable) CAIStateGroupBaseScaffold : public CAIStateGroupBase { public: CAIStateGroupBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroupBaseScaffold::CAIStateGroupBaseScaffold() { }
#pragma inline_depth()
}

#pragma optimize("", on)    // back to the catalog's options: the constructor below is speed code in Fable.exe (zeros written with a full `mov`, the vtable store scheduled between `lea ecx` and the call)

CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase()
    : MinHeightToKeepAboveGround(0.0f)
    , MinHeightToKeepAboveGroundInFlight(2.0f)
    , MaxHeightAboveGround(10.0f)
    , FlightRange(10.0f)
{
}
