// CAIStateGroup_BirdGroundWander::Alloc() -- the AI state-group factory: new CAIStateGroup_BirdGroundWander (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_BirdGroundWander vftable 0x01289670
// Leaf: ?Alloc@CAIStateGroup_BirdGroundWander@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FF8CE, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_BirdGroundWander@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_BirdGroundWander) (Ego_r.pdb, header assert); vftable 0x01289670 (RTTI .?AVCAIStateGroup_BirdGroundWander@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_BirdGroundWander's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_BirdGroundWander` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupBirdGroundWander_Initialise_008fd892.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Plus the add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS (agent BEH7): the compiled branch declared no Alloc; it adds the public static
//   declaration right after the class head (public: ... private:, the GETNAME_ALLOC shape). No layout or vfptr change.
#define FABLE_RETAIL_CAISTATEGROUP_BIRDGROUNDWANDER_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_BIRDGROUNDWANDER
#define FABLE_RETAIL_CAISTATEGROUP_BIRDGROUNDWANDER_INITIALISE_DECL
#include "engine/CAIStateGroup_BirdGroundWander.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_BirdGroundWander::Alloc()
{
    return new CAIStateGroup_BirdGroundWander;
}