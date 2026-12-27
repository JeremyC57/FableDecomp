// CAIStateGroup_ApprenticeHero::Alloc() -- the AI state-group factory: new CAIStateGroup_ApprenticeHero (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x008FE862 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_ApprenticeHero@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901D93, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ApprenticeHero@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_ApprenticeHero) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_ApprenticeHero@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FE862.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_IMPLICIT_CTOR   // R1
#include "engine/CAIStateGroup_ApprenticeHero.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ApprenticeHero::Alloc()
{
    return new CAIStateGroup_ApprenticeHero;
}