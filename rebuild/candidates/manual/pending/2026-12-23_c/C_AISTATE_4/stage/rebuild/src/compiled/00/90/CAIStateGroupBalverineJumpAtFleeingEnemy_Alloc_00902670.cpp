// CAIStateGroup_BalverineJumpAtFleeingEnemy::Alloc() -- the AI state-group factory: new CAIStateGroup_BalverineJumpAtFleeingEnemy (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x0090054E when the block is not null
// Leaf: ?Alloc@CAIStateGroup_BalverineJumpAtFleeingEnemy@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902670, 22 bytes. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BalverineJumpAtFleeingEnemy@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_BalverineJumpAtFleeingEnemy) (Ego_r.pdb, header assert);
//   ctor ??0CAIStateGroup_BalverineJumpAtFleeingEnemy@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x0090054E.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINEJUMPATFLEEINGENEMY
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINEJUMPATFLEEINGENEMY_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINEJUMPATFLEEINGENEMY_IMPLICIT_CTOR   // R1
#define FABLE_RETAIL_CAISTATEGROUP_BALVERINEJUMPATFLEEINGENEMY_RTTI_DECLS
#include "engine/CAIStateGroup_BalverineJumpAtFleeingEnemy.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BalverineJumpAtFleeingEnemy::Alloc()
{
    return new CAIStateGroup_BalverineJumpAtFleeingEnemy;
}