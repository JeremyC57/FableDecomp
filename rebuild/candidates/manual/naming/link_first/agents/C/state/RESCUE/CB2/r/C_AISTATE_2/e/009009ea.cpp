// CAIStateGroup_MinionBehaviourCrowdBase::CAIStateGroup_MinionBehaviourCrowdBase() -- the base class, the class table, then the three tracked pointers
// Leaf: ??0CAIStateGroup_MinionBehaviourCrowdBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009009EA, 68 bytes, thiscall, `ret`.
// Identity: stores the class table 0x0128C494 (RTTI .?AVCAIStateGroup_MinionBehaviourCrowdBase@@, 18 slots, 14 to 17 pure); Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 three times: PCrowdThing +0x14 (class table
//   0x01237F1C, const CThing), PTaskCrowd +0x1C (0x0128B0B8, CVillageTaskCrowd), MyMessageEvent +0x24 (0x0128B0C0, const CMessageEvent).
// Class (account C, 2026-12-26): on engine/CAIStateGroup_MinionBehaviourCrowdBase.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_CTOR_INLINE
#pragma optimize("s", on)   // the deleting destructor 0x00900A51 is size-mode code, the one of CIntelligentPointer<const CThing> (0x0048A4F0) speed-mode code
#include "engine/CIntelligentPointer.h"
class CThing;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionBehaviourCrowdBase.h"

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_MinionBehaviourCrowdBaseScaffold : public CAIStateGroup_MinionBehaviourCrowdBase { public: CAIStateGroup_MinionBehaviourCrowdBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_MinionBehaviourCrowdBaseScaffold::CAIStateGroup_MinionBehaviourCrowdBaseScaffold() { }
#pragma inline_depth()
}
