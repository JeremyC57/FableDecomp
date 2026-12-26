// CAIStateGroup_IceTrollPoundGroundAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_IceTrollPoundGroundAttack (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x0090135E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_IceTrollPoundGroundAttack@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902B48, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_IceTrollPoundGroundAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_IceTrollPoundGroundAttack) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_IceTrollPoundGroundAttack@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090135E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLPOUNDGROUNDATTACK_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_IceTrollPoundGroundAttack.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_IceTrollPoundGroundAttack::Alloc()
{
    return new CAIStateGroup_IceTrollPoundGroundAttack;
}