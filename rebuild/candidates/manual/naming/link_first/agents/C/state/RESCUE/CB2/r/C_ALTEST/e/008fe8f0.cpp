// Leaf: ??0CAIStateGroup_AvoidRegionExit@@QAE@XZ
// CAIStateGroup_AvoidRegionExit::Alloc() -- the AI state-group factory: new CAIStateGroup_AvoidRegionExit (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_AvoidRegionExit vftable 0x0128AFC0
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901E45, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_AvoidRegionExit@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_AvoidRegionExit) (Ego_r.pdb, header assert); vftable 0x0128AFC0 (RTTI .?AVCAIStateGroup_AvoidRegionExit@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_AvoidRegionExit's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_AvoidRegionExit` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_AVOIDREGIONEXIT_VIRTUAL_MODEL (the landed sibling
//   Initialise 0x0092BC50's preamble, plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration).
#define FABLE_RETAIL_CAISTATEGROUP_AVOIDREGIONEXIT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_AvoidRegionExit.h"


#pragma optimize("",on)
namespace {
void* ReferenceConstructor() { return new CAIStateGroup_AvoidRegionExit; }   // Fidelity: scaffolding, not retail; unused: a use of the constructor in speed mode
}
#pragma optimize("s",on)
