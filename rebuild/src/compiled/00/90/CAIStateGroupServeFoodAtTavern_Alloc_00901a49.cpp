// CAIStateGroup_ServeFoodAtTavern::Alloc() -- the AI state-group factory: new CAIStateGroup_ServeFoodAtTavern (operator new 0x00BFEA1A, 0x4C bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_ServeFoodAtTavern vftable 0x0128AA7C
// Leaf: ?Alloc@CAIStateGroup_ServeFoodAtTavern@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901A49, 36 bytes (/Os: push esi ; push 0x4c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ServeFoodAtTavern@@SIPAVCAIStateGroupBase@@XZ; push 0x4c = sizeof(CAIStateGroup_ServeFoodAtTavern) (Ego_r.pdb, header assert); vftable 0x0128AA7C (RTTI .?AVCAIStateGroup_ServeFoodAtTavern@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_ServeFoodAtTavern's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_ServeFoodAtTavern` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupServeFoodAtTavern_SetPlaceForSelf_008fe66e.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOOD_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_SERVEFOODATTAVERN_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
#include "engine/CAIStateGroup_ServeFoodAtTavern.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ServeFoodAtTavern::Alloc()
{
    return new CAIStateGroup_ServeFoodAtTavern;
}