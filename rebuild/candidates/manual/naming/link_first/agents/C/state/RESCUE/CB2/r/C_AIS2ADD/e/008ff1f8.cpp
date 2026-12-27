// CAIStateGroup_UsesSeat::CAIStateGroup_UsesSeat() -- base, own class table, the seat pointer, no seat position yet.
// Leaf: ??0CAIStateGroup_UsesSeat@@IAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FF1F8, 51 bytes, thiscall, `ret`. Written and protected in Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (PSeat +0x14, class table 0x0125A858 =
//   CIntelligentPointer<CThingObject>). Own class table 0x0128B53C (RTTI .?AVCAIStateGroup_UsesSeat@@).
// Shape: SeatPosIndex = -1 is an initialiser (its store follows the member constructor); GotSeatPos, Sitting and SittingOnBench are cleared in the body from
//   one `xor al,al`. SeatPos stays unset.
// Class (account C, 2026-12-27): engine/CAIStateGroup_UsesSeat.h over engine/CAIStateGroupBase.h; before, a local model without the virtual functions.
//   The object also holds the deleting destructor 0x008FF22B (slot 0), whose row is a thin row of this file.
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
class CThing; class CWorld; class CThingAICreature;
#include "engine/CAIStateGroupBase.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroup_UsesSeat.h"

CAIStateGroup_UsesSeat::CAIStateGroup_UsesSeat()
    : SeatPosIndex(-1)
{
    GotSeatPos = false;
    Sitting = false;
    SittingOnBench = false;
}

namespace {
#pragma inline_depth(0)
void DestroyOne(CAIStateGroup_UsesSeat* group)   // Fidelity: scaffolding, not retail; unused: a call of the destructor, so that the compiler writes it out of line
{ group->CAIStateGroup_UsesSeat::~CAIStateGroup_UsesSeat(); }
#pragma inline_depth()
}
