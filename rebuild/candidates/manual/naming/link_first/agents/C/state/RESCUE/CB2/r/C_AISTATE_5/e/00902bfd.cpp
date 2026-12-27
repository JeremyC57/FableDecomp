// CAIStateGroup_TavernKeeper::Alloc() -- the AI state-group factory: new CAIStateGroup_TavernKeeper (operator new 0x00BFEA1A, 0x68 bytes), then a tail jump to the out-of-line default constructor 0x00901783 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_TavernKeeper@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902BFD, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_TavernKeeper@@SIPAVCAIStateGroupBase@@XZ; push 0x68 = sizeof(CAIStateGroup_TavernKeeper) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_TavernKeeper@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901783.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingBuilding> is speed-mode code in Fable.exe (0x0050F3A0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingBuilding
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_TavernKeeper.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_TavernKeeper::Alloc()
{
    return new CAIStateGroup_TavernKeeper;
}