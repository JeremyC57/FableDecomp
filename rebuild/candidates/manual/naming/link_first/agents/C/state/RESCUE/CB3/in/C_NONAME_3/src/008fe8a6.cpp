// CAIStateGroup_SkillPractice::CAIStateGroup_SkillPractice() -- base CAIStateGroup_ApprenticeHero(), then this class's own vtable
// Leaf: ??0CAIStateGroup_SkillPractice@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FE8A6, 18 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128AF1C (RTTI .?AVCAIStateGroup_SkillPractice@@, base chain CAIStateGroup_ApprenticeHero : CAIStateGroupBase : CBaseClass); FableWin.pdb ??0CAIStateGroup_SkillPractice@@QAE@XZ.
// Callees: CAIStateGroup_ApprenticeHero::CAIStateGroup_ApprenticeHero 0x008FE862 (??0CAIStateGroup_ApprenticeHero@@QAE@XZ, Ego_r.pdb / FableWin.pdb; the callee stores the CAIStateGroup_ApprenticeHero vtable).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass); no member is touched, so none is modelled.
// Shape: a polymorphic class with no members of its own to initialise.
// History: generated in a chunk batch ("One of 265 bodies of this shape") over the invented base ??0CAIStateGroupBase@N_008fe862@@QAE@XZ;
//   re-authored on the RTTI / PDB classes in naming wave 32 (family aisd).
#pragma optimize("s", on)   // the deleting destructor 0x00901DE9 has the size-optimised form (28 bytes)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"                  // CAIStateGroupBase : CBaseClass (0x14), ctor 0x008FD255

class CAIStateGroup_ApprenticeHero : public CAIStateGroupBase {                   // RTTI CAIStateGroup_ApprenticeHero : CAIStateGroupBase
protected:
    virtual void InitStateGroup(const CWorld& world, CThingAICreature& creature);   // slot 13
    virtual bool IsRunnable();                                           // slot 11
    virtual void Update();                                               // slot 12
    virtual bool InitCreaturePosition();                                 // slot 3
    virtual bool IsTimingCritical() const;                               // slot 7
    virtual bool PracticeSkills();                                       // slot 14
public:
    virtual ~CAIStateGroup_ApprenticeHero();   // 0x008FE880, called by the deleting destructor
    CAIStateGroup_ApprenticeHero();                     // 0x008FE862 ??0CAIStateGroup_ApprenticeHero@@QAE@XZ (Ego_r.pdb / FableWin.pdb)
};

class CAIStateGroup_SkillPractice : public CAIStateGroup_ApprenticeHero {      // vtable 0x0128AF1C
protected:
    virtual bool IsRunnable();                                           // slot 11, 0x0092B360
    virtual void Update();                                               // slot 12, 0x0092B3A0
    virtual bool PracticeSkills();                                       // slot 14, 0x0092B3E0
public:
    CAIStateGroup_SkillPractice();
};

inline CAIStateGroup_SkillPractice::CAIStateGroup_SkillPractice()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CAIStateGroup_SkillPractice(); }
#pragma inline_depth()
}
