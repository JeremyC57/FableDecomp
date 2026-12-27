// CAIStateGroup_JackDragon::Alloc() -- the AI state-group factory: new CAIStateGroup_JackDragon (operator new 0x00BFEA1A, 0x140 bytes), then a tail jump to the out-of-line default constructor 0x00900647 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_JackDragon@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090269C, 25 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_JackDragon@@SIPAVCAIStateGroupBase@@XZ; push 0x140 = sizeof(CAIStateGroup_JackDragon) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_JackDragon@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900647.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_RTTI_DECLS
#include "engine/CAIStateGroup_JackDragon.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_JackDragon::Alloc()
{
    return new CAIStateGroup_JackDragon;
}