// CAIStateGroup_StealthSeekEnemy::Alloc() -- the AI state-group factory: new CAIStateGroup_StealthSeekEnemy (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x008FF588 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_StealthSeekEnemy@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009022EC, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_StealthSeekEnemy@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_StealthSeekEnemy) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_StealthSeekEnemy@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF588.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_StealthSeekEnemy.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_StealthSeekEnemy::Alloc()
{
    return new CAIStateGroup_StealthSeekEnemy;
}