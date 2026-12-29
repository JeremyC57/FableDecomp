// CAIStateGroup_NonVillageGuardPatrol::FindNextGuardPatrolPosition() -- move CurrentGuardpostThing on to the current track node's successor, or wrap to the track's start node when the node has none; stay put when neither exists
// Leaf: ?FindNextGuardPatrolPosition@CAIStateGroup_NonVillageGuardPatrol@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093CAB0, length 104 bytes, thiscall, plain `ret`.
// Identity: FableWin.pdb ?FindNextGuardPatrolPosition@CAIStateGroup_NonVillageGuardPatrol@@AAEXXZ (private, no arguments);
//   member CurrentGuardpostThing (Ego_r.pdb: CIntelligentPointer<const CThingTrackNode> at +0x14; its converting temporary stores
//   the CIntelligentPointer<const CThingTrackNode> vtable 0x0125A894, as in the landed sibling Cleanup 0x0093CA60). The landed
//   sibling Update 0x0093CB20 carries this exact body inlined (same successor read, same per-arm assignments).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice on the member, once on the temporary),
//   CThingTrackNode::PeekTrackStartNode() const 0x00836DA0, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10,
//   SetPItem 0x00A01B90 (temporary, then member), ~CBaseIntelligentPointer 0x00A01C10.
// Shape: one whole `CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(next);` statement per arm. VC7.1 merges
//   the two identical tails into one block and keeps the merged block's this-before-argument order (`lea ecx,[esp+8]` before
//   `push edi`, `mov ecx,esi` before `push eax`) and the member address in esi / the successor in edi. A single assignment
//   after an early-return null test pushes before forming ecx and swaps esi/edi (the parked 2026-10-15 form).
// Layout: engine/CAIStateGroupBase.h, engine/CIntelligentPointer.h and engine/CThingTrackNode.h; the successor is NextNode at +0xD0
//   (the retail offset; Ego_r's class is longer), read through the inline PeekNextNode().
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CTHINGPHYSICAL_PEEKPOS
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_PEEK_START
#define FABLE_RETAIL_CTHINGTRACKNODE_PEEK_NEXT
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingTrackNode.h"

class CAIStateGroup_NonVillageGuardPatrol : public CAIStateGroupBase {   // local: engine/CAIStateGroup_NonVillageGuardPatrol.h does not declare FindNextGuardPatrolPosition
    CIntelligentPointer<const CThingTrackNode> CurrentGuardpostThing;   // +0x14
    void FindNextGuardPatrolPosition();
};

void CAIStateGroup_NonVillageGuardPatrol::FindNextGuardPatrolPosition()
{
    const CThingTrackNode* next = CurrentGuardpostThing.Get()->PeekNextNode();
    if (next != 0)
        CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(next);
    else {
        next = CurrentGuardpostThing.Get()->PeekTrackStartNode();
        if (next != 0)
            CurrentGuardpostThing = CIntelligentPointer<const CThingTrackNode>(next);
    }
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
