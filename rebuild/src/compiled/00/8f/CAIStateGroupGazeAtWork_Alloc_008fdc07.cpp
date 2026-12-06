// CAIStateGroup_GazeAtWork::Alloc() -- the AI state-group factory: new CAIStateGroup_GazeAtWork (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x009182D0 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_GazeAtWork@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FDC07, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_GazeAtWork@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_GazeAtWork) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_GazeAtWork@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009182D0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_RUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_ALLOC_DECLS
#include "engine/CAIStateGroup_GazeAtWork.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_GazeAtWork::Alloc()
{
    return new CAIStateGroup_GazeAtWork;
}