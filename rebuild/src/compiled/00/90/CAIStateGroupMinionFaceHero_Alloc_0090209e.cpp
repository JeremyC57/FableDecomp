// CAIStateGroup_MinionFaceHero::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionFaceHero (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x008FEFB9 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionFaceHero@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090209E, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionFaceHero@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MinionFaceHero) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_MinionFaceHero@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FEFB9.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_IMPLICIT_CTOR   // R1
// The deleting destructor of CIntelligentPointer<const CThingPlayerCreature> is speed-mode code in Fable.exe (0x0048A4D0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
class CThingPlayerCreature;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_INITIALISE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_OVERRIDES
#include "engine/CAIStateGroup_MinionFaceHero.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionFaceHero::Alloc()
{
    return new CAIStateGroup_MinionFaceHero;
}