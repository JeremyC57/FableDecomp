// CAIStateGroup_SkillPractice::IsRunnable() -- once a minute, runnable when a practice dummy is available
// Leaf: ?IsRunnable@CAIStateGroup_SkillPractice@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092B360, length 53 bytes (+ int3 padding), slot 11 of the class table 0x0128AF1C.
// Callees: CWorld::GetFrame @ 0x0049D870, CAIStateGroup_ApprenticeHero::GetDummy @ 0x0092A0C0.
// Global: CMainGameComponent::ConstantFPS @ 0x01375550, read through GetConstantFPS.
// Class: RTTI .?AVCAIStateGroup_SkillPractice@@ : CAIStateGroup_ApprenticeHero : CAIStateGroupBase; it adds no member (sizeof 0x30).
// Shape: when the practice is due, a dummy makes it runnable, otherwise it is put off by sixty seconds of frames. The frames per second
// are read into a local before the second GetFrame call.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_DUMMY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_ApprenticeHero.h"

class CAIStateGroup_SkillPractice : public CAIStateGroup_ApprenticeHero {
protected:
    virtual bool IsRunnable();        // slot 11, 0x0092B360
    virtual bool PracticeSkills();    // slot 14, 0x0092B3E0
};

bool CAIStateGroup_SkillPractice::IsRunnable()
{
    if (NextFramePractice < CWorld::GetFrame()) {
        if (GetDummy())
            return true;
        long fps = CMainGameComponent::GetConstantFPS();
        NextFramePractice = CWorld::GetFrame() + fps * 60;
    }
    return false;
}
