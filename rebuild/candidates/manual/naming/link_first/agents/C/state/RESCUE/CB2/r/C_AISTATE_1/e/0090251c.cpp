// CAIStateGroup_LightHomeCandle::Alloc() -- the AI state-group factory: new CAIStateGroup_LightHomeCandle (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x00900008 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_LightHomeCandle@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090251C, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_LightHomeCandle@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_LightHomeCandle) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_LightHomeCandle@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900008.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTHOMECANDLE_REAL_PCANDLE
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_LightHomeCandle.h"
#define FABLE_RETAIL_CAISTATEGROUP_LIGHTWORKCANDLE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_LightWorkCandle.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_LightHomeCandle::Alloc()
{
    return new CAIStateGroup_LightHomeCandle;
}

// CAIStateGroup_LightWorkCandle derives from this class and stood in the same source file. With two deleting destructors that use it, the destructor 0x008FDC43
// stays a function of its own, which the deleting destructor 0x0090002F calls.
namespace
{
void* CreateLightWorkCandle()   // Fidelity: scaffolding, not retail; unused: creates the derived class, so that both deleting destructors are in this object
{
    return new CAIStateGroup_LightWorkCandle;
}
}
