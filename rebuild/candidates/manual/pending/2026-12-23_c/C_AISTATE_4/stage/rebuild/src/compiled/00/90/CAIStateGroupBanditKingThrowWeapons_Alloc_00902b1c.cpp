// CAIStateGroup_BanditKingThrowWeapons::Alloc() -- the AI state-group factory: new CAIStateGroup_BanditKingThrowWeapons (operator new 0x00BFEA1A, 0x1c bytes), then a tail jump to the out-of-line default constructor 0x009012C2 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BanditKingThrowWeapons@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902B1C, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BanditKingThrowWeapons@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_BanditKingThrowWeapons) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BanditKingThrowWeapons@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x009012C2.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGTHROWWEAPONS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGTHROWWEAPONS_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITKINGTHROWWEAPONS_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThingPlayerCreature> is speed-mode code in Fable.exe (0x0044AA60), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_BanditKingThrowWeapons.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BanditKingThrowWeapons::Alloc()
{
    return new CAIStateGroup_BanditKingThrowWeapons;
}