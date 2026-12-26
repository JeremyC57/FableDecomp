// CAIStateGroup_SkillPractice::Alloc() -- the AI state-group factory: new CAIStateGroup_SkillPractice (operator new 0x00BFEA1A, 0x30 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_ApprenticeHero::CAIStateGroup_ApprenticeHero 0x008FE862, then the CAIStateGroup_SkillPractice vftable 0x0128AF1C
// Leaf: ?Alloc@CAIStateGroup_SkillPractice@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901DC5, 36 bytes (/Os: push esi ; push 0x30 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_ApprenticeHero::CAIStateGroup_ApprenticeHero ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_SkillPractice@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_SkillPractice) (Ego_r.pdb 48 bytes, no own
//   members); vftable 0x0128AF1C (RTTI .?AVCAIStateGroup_SkillPractice@@, 15 slots).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_SkillPractice's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_SkillPractice` inlines the implicit one, as retail does; its base CAIStateGroup_ApprenticeHero does the same, and this object writes its constructor 0x008FE862 out of line.
// Layout: no engine header models CAIStateGroup_SkillPractice, so it is declared here (the no-header form of the landed CAIStateGroup_KidPlayHopscotch::Alloc 0x0090243A) on its
//   RTTI direct base CAIStateGroup_ApprenticeHero (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroup_ApprenticeHero.h (the landed ApprenticeHero::Alloc 0x00901D93's preamble).
//   Declared: Alloc and the class's own virtual overrides, each in its Ego_r.pdb + FableWin.pdb spelling (protected `MAE`): IsRunnable slot 11 0x0092B360, Update slot 12
//   0x0092B3A0, PracticeSkills slot 14 0x0092B3E0. Nothing else is defined.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_IMPLICIT_CTOR   // R1: the base
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_ApprenticeHero.h"
class CAIStateGroup_SkillPractice : public CAIStateGroup_ApprenticeHero {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x00901DC5
protected:
    virtual bool IsRunnable();                                         // slot 11 0x0092B360 ?IsRunnable@CAIStateGroup_SkillPractice@@MAE_NXZ
    virtual void Update();                                             // slot 12 0x0092B3A0 ?Update@CAIStateGroup_SkillPractice@@MAEXXZ
    virtual bool PracticeSkills();                                     // slot 14 0x0092B3E0 ?PracticeSkills@CAIStateGroup_SkillPractice@@MAE_NXZ
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_SkillPractice) == 0x30);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_SkillPractice::Alloc()
{
    return new CAIStateGroup_SkillPractice;
}