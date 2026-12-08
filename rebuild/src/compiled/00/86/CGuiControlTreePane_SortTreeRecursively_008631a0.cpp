// CCreatureInteraction::~CCreatureInteraction() -- the participant list dies: its _List_base destructor (clear + free the sentinel) is called out of line, as a tail jump
// Leaf: ??1CCreatureInteraction@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008631A0, 5 bytes: `jmp 0x006F09D0` (+ int3 padding).
// Name (NFB9 2026-12-08, run dd2_ci; was the made-up free-function forwarder `_Forward` with no self line): Ego_r.pdb 0x00831F10 and FableWin.pdb
//   0x02830940 ??1CCreatureInteraction@@QAE@XZ. Identity: the body's two retail callers are the scalar deleting destructor 0x006685F0 (`call;
//   test [esp+8],1; operator delete`) and CCountedPointer<CCreatureInteraction>::DeleteData 0x00668E20 (Ego_r 0x00545440 + FableWin 0x01DA67E0,
//   the count block's DeleteFunc stored by Reset 0x00669440); Ego_r places the destructor just before the ctor (0x00831F10 / 0x00831FA0) as retail
//   does (0x008631A0 / 0x00863200). Not an ICF fold: the jump target 0x006F09D0 is ~_List_base<CThingCreatureBase*> itself (its own landed self).
// Shape: engine/CCreatureInteraction.h (Participants std::list<CThingCreatureBase*> +0, Type +4) with the add-only
//   FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL; the empty user body leaves the implicit member destruction: ~list -> ~_List_base, declared out of
//   line here (FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE, the landed 0x006F09D0 body), which VC7.1 turns into the tail jump.
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL
#include "engine/CCreatureInteraction.h"

CCreatureInteraction::~CCreatureInteraction()
{
}
