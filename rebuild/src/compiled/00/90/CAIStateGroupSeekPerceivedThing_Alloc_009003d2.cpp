// CAIStateGroup_SeekPerceivedThing::Alloc() -- the AI state-group factory: new CAIStateGroup_SeekPerceivedThing (operator new 0x00BFEA1A, 0x18 bytes) with its compiler-generated default constructor inlined: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, then the CAIStateGroup_SeekPerceivedThing vftable 0x01289D24
// Leaf: ?Alloc@CAIStateGroup_SeekPerceivedThing@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009003D2, 36 bytes (/Os: push esi ; push 0x18 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroupBase::CAIStateGroupBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SeekPerceivedThing@@SIPAVCAIStateGroupBase@@XZ; push 0x18 = sizeof(CAIStateGroup_SeekPerceivedThing) (Ego_r.pdb, header assert); vftable 0x01289D24 (RTTI .?AVCAIStateGroup_SeekPerceivedThing@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_SeekPerceivedThing's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_SeekPerceivedThing` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupSeekPerceivedThing_Cleanup_0091b330.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Plus the add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS (agent BEH7): the compiled branch declared no Alloc; it adds the public static
//   declaration right after the class head (public: ... private:, the GETNAME_ALLOC shape). No layout or vfptr change.
#define FABLE_RETAIL_CAISTATEGROUP_SEEKPERCEIVEDTHING_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUP_SEEKPERCEIVEDTHING
#include "engine/fable_ai_action_enums.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroup_SeekPerceivedThing.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SeekPerceivedThing::Alloc()
{
    return new CAIStateGroup_SeekPerceivedThing;
}