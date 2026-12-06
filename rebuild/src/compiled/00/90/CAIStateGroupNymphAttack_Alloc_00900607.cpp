// CAIStateGroup_NymphAttack::Alloc() -- the AI state-group factory: new CAIStateGroup_NymphAttack (operator new 0x00BFEA1A, 0x14 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_NymphAttack vftable 0x01289E78
// Leaf: ?Alloc@CAIStateGroup_NymphAttack@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00900607, 36 bytes (/Os: push esi ; push 0x14 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_NymphAttack@@SIPAVCAIStateGroupBase@@XZ; push 0x14 = sizeof(CAIStateGroup_NymphAttack) (Ego_r.pdb, header assert); vftable 0x01289E78 (RTTI .?AVCAIStateGroup_NymphAttack@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_NymphAttack's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_NymphAttack` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupNymphAttack_Update_0091c6a0.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Plus the add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS (agent BEH7): the compiled branch declared no Alloc; it adds the public static
//   declaration right after the class head (public: ... private:, the GETNAME_ALLOC shape). No layout or vfptr change.
#define FABLE_RETAIL_CAISTATEGROUP_NYMPHATTACK_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_COMBATPERFORMACTION
#include "engine/CAIStateGroup_NymphAttack.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_NymphAttack::Alloc()
{
    return new CAIStateGroup_NymphAttack;
}