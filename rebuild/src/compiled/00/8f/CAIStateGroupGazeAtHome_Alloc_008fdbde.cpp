// CAIStateGroup_GazeAtHome::Alloc() -- the AI state-group factory: new CAIStateGroup_GazeAtHome (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x009182B0 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_GazeAtHome@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FDBDE, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_GazeAtHome@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_GazeAtHome) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_GazeAtHome@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009182B0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_RTTI_DECLS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATHOME_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATHOME_ALLOC_DECLS
#include "engine/CAIStateGroup_GazeAtHome.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_GazeAtHome::Alloc()
{
    return new CAIStateGroup_GazeAtHome;
}