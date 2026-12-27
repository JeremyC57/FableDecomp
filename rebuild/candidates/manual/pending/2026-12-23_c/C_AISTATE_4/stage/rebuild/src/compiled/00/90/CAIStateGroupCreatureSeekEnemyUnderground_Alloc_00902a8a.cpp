// CAIStateGroup_CreatureSeekEnemyUnderground::Alloc() -- the AI state-group factory: new CAIStateGroup_CreatureSeekEnemyUnderground (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x0090107A when the block is not null
// Leaf: ?Alloc@CAIStateGroup_CreatureSeekEnemyUnderground@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902A8A, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CreatureSeekEnemyUnderground@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_CreatureSeekEnemyUnderground) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_CreatureSeekEnemyUnderground@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090107A.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<const CThing> is speed-mode code in Fable.exe (0x0048A4F0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
class CThing;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_CREATURESEEKENEMYUNDERGROUND_OVERRIDES
#include "engine/CAIStateGroup_CreatureSeekEnemyUnderground.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CreatureSeekEnemyUnderground::Alloc()
{
    return new CAIStateGroup_CreatureSeekEnemyUnderground;
}