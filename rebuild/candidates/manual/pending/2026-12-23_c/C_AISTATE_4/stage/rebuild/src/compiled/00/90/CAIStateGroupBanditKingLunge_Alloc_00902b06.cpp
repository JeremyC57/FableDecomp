// CAIStateGroup_BanditKingLunge::Alloc() -- the AI state-group factory: new CAIStateGroup_BanditKingLunge (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00901274 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BanditKingLunge@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902B06, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BanditKingLunge@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_BanditKingLunge) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BanditKingLunge@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00901274.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGLUNGE
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGLUNGE_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGLUNGE_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingPlayerCreature> is speed-mode code in Fable.exe (0x0044AA60), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGLUNGE_INITIALISE
#include "engine/CAIStateGroup_BanditKingLunge.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BanditKingLunge::Alloc()
{
    return new CAIStateGroup_BanditKingLunge;
}