// CAIStateGroup_HandyMan::Alloc() -- the AI state-group factory: new CAIStateGroup_HandyMan (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_HandyMan vftable 0x01289CA0
// Leaf: ?Alloc@CAIStateGroup_HandyMan@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009002EF, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_HandyMan@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_HandyMan) (Ego_r.pdb, header assert); vftable 0x01289CA0 (RTTI .?AVCAIStateGroup_HandyMan@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_HandyMan's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_HandyMan` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupHandyMan_IsRunnable_0091b170.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Plus the add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS (agent BEH7): the compiled branch declared no Alloc; it adds the public static
//   declaration right after the class head (public: ... private:, the GETNAME_ALLOC shape). No layout or vfptr change.
#define FABLE_RETAIL_CAISTATEGROUP_HANDYMAN_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_HANDYMAN
#include "engine/CAIStateGroup_HandyMan.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_HandyMan::Alloc()
{
    return new CAIStateGroup_HandyMan;
}