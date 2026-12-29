// CCombatActionBase::GetPActiveStrikeEvent() -- the action's active strike event that finishes first: runs the anonymous-namespace CGetActiveStrikeEventThatIsFirstToFinish functor over the strike-event list and returns the event it kept (null when none is active)
// Leaf: ?GetPActiveStrikeEvent@CCombatActionBase@@IAEPAVCStrikeEvent@1@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00856E50, 70 bytes, __fastcall, plain `ret`.
// Identity: Ego_r.pdb ?GetPActiveStrikeEvent@CCombatActionBase@@IAEPAVCStrikeEvent@1@XZ (the non-const overload: the
//   callers 0x00858276 / 0x008584C1 push_back into the returned event's vector at +0x1c); Ego_r's for_each over the same
//   list names the functor CGetActiveStrikeEventThatIsFirstToFinish@?A0xad05d24c. The manifest label
//   "CCombatActionBase_GetFirstActiveStrikeEvent" is an autoname.
// Callee: std::for_each<list<CCountedPointer<CStrikeEvent> >::iterator, CGetActiveStrikeEventThatIsFirstToFinish>
//   0x0085A9C0 (__fastcall under /Gr: the hidden functor return in ecx, both iterators and the 12-byte functor by value).
// Layout: CCreatureActionBase FramesRunning +0x1c (rebuild/include/engine/CCreatureActionBase.h); the STLport strike-event
//   list (one sentinel pointer) at +0xbc. Functor {frame, kept event = 0, earliest finish = 1000000}.
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"

namespace {   // the PDBs have it in an anonymous namespace
class CGetActiveStrikeEventThatIsFirstToFinish {
public:
    CGetActiveStrikeEventThatIsFirstToFinish(long frame) : Frame(frame), PStrikeEvent(0), FirstFinishFrame(1000000) { }
    void operator()(const CCountedPointer<CCombatActionBase::CStrikeEvent>& strikeEvent);
    long                             Frame;
    CCombatActionBase::CStrikeEvent* PStrikeEvent;
    long                             FirstFinishFrame;
};
}

CCombatActionBase::CStrikeEvent* CCombatActionBase::GetPActiveStrikeEvent()
{
    return std::for_each(StrikeEvents.begin(), StrikeEvents.end(),
                         CGetActiveStrikeEventThatIsFirstToFinish(FramesRunning)).PStrikeEvent;
}
