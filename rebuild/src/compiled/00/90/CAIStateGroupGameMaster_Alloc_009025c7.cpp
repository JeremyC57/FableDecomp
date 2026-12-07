// CAIStateGroup_GameMaster::Alloc() -- the AI state-group factory: new CAIStateGroup_GameMaster (operator new 0x00BFEA1A, 0xB0 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_GoToPub::CAIStateGroup_GoToPub 0x00900173, then the CAIStateGroup_GameMaster vftable 0x0128BFC4
// Leaf: ?Alloc@CAIStateGroup_GameMaster@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009025C7, 39 bytes (/Os: push esi ; push 0xb0 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_GoToPub::CAIStateGroup_GoToPub ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_GameMaster@@SIPAVCAIStateGroupBase@@XZ; push 0xb0 = sizeof(CAIStateGroup_GameMaster) (Ego_r.pdb, header assert); vftable 0x0128BFC4 (RTTI .?AVCAIStateGroup_GameMaster@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_GameMaster's default ctor compiler-generated (R1_CTOR_FLAGS.tsv) and engine/CAIStateGroup_GameMaster.h declares none,
//   so `new CAIStateGroup_GameMaster` inlines the implicit one, as retail does; its base CAIStateGroup_GoToPub declares its out-of-line ctor (the landed row 0x00900173, header line).
//   Preamble: the landed GoToPub::Alloc 0x00902582's (the header's documented needs).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GOTOPUB
#include "engine/CAIStateGroup_GameMaster.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_GameMaster::Alloc()
{
    return new CAIStateGroup_GameMaster;
}