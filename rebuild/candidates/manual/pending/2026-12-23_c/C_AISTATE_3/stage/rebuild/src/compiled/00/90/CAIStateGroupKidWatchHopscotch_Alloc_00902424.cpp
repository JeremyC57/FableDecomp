// CAIStateGroup_KidWatchHopscotch::Alloc() -- the AI state-group factory: new CAIStateGroup_KidWatchHopscotch (operator new 0x00BFEA1A, 0x44 bytes), then a tail jump to the out-of-line default constructor 0x008FFBA4 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_KidWatchHopscotch@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902424, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_KidWatchHopscotch@@SIPAVCAIStateGroupBase@@XZ; push 0x44 = sizeof(CAIStateGroup_KidWatchHopscotch) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_KidWatchHopscotch@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFBA4.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_KIDWATCHHOPSCOTCH_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_KIDWATCHHOPSCOTCH_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_KidWatchHopscotch.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_KidWatchHopscotch::Alloc()
{
    return new CAIStateGroup_KidWatchHopscotch;
}