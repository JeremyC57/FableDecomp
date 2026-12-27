// CAIStateGroup_IceTrollIcicleAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_IceTrollIcicleAttack (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x00901310 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_IceTrollIcicleAttack@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902B32, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_IceTrollIcicleAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_IceTrollIcicleAttack) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_IceTrollIcicleAttack@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901310.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_ALLOC_DECLS
#define FABLE_RETAIL_ICETROLL_ICICLE_RUNNABLE_PASS32   // the tracked pointer with its real type
class CThing;
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_IceTrollIcicleAttack.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_IceTrollIcicleAttack::Alloc()
{
    return new CAIStateGroup_IceTrollIcicleAttack;
}