// Leaf: ??0CAIStateGroup_EarthTroll@@QAE@XZ
// CAIStateGroup_EarthTroll::Alloc() -- the AI state-group factory: new CAIStateGroup_EarthTroll (operator new 0x00BFEA1A, 0x34 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_TrollBase::CAIStateGroup_TrollBase 0x0090035D, then the CAIStateGroup_EarthTroll vftable 0x0128C044
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902620, 36 bytes (/Os: push esi ; push 0x34 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_TrollBase::CAIStateGroup_TrollBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_EarthTroll@@SIPAVCAIStateGroupBase@@XZ; push 0x34 = sizeof(CAIStateGroup_EarthTroll) (Ego_r.pdb, header assert); vftable 0x0128C044 (RTTI .?AVCAIStateGroup_EarthTroll@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_EarthTroll's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_EarthTroll` inlines the implicit one, as retail does. Preamble: the landed includer CTCCombat_ResetComboChainPos_00733210.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Plus the add-only opt-in FABLE_RETAIL_<CLASS>_ALLOC_DECLS (agent BEH7): the compiled branch declared no Alloc; it adds the public static
//   declaration right after the class head (public: ... private:, the GETNAME_ALLOC shape). No layout or vfptr change.
#define FABLE_RETAIL_CAISTATEGROUP_EARTHTROLL_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_RTTI_DECLS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION_NOWAIT
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE
#define FABLE_RETAIL_CAISTATEGROUP_EARTHTROLL
#include "engine/CAIStateGroup_EarthTroll.h"


#pragma optimize("",on)
namespace {
void* ReferenceConstructor() { return new CAIStateGroup_EarthTroll; }   // Fidelity: scaffolding, not retail; unused: a use of the constructor in speed mode
}
#pragma optimize("s",on)
