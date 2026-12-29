// CAIStateGroup_ApprenticeHero::GetDummy() -- starting from a random dummy type, pick the first free type whose dummy can be found
// Leaf: ?GetDummy@CAIStateGroup_ApprenticeHero@@IAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0092A0C0, length 346 bytes.
// Callees: CAIStateGroupBase::GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890 (GFRandom expanded), the CVectorMap LowerBound expanded
//          (component TCI_AI_SCRATCHPAD, 0xAA; its result is not used), IsDummyTypeLegal expanded (the three "in use" bytes @ 0x013BAE18..1A),
//          CCharString(const char*, long) @ 0x0099EBF0 ("MeleePractice" @ 0x01291A18, "SkillTarget" @ 0x01291A28, "WillDummy"
//          @ 0x01291A34, "" @ 0x0122D70E), GetObjectWithScriptName @ 0x00929FC0, ~CCharString @ 0x0099EAE0.
// Names: Ego_r.pdb and FableWin.pdb (GetDummy, GetDummyName, IsDummyTypeLegal: all protected).
// Shape: the start type is GFRandom(3), unsigned; the candidate `(start + i) % 3` is signed; an inner search loop breaks on a legal type,
//          `if (i == 3)` gives up; GetDummyName returns the string by value from a switch (the four constructor calls share one call);
//          a miss counts i up inside the string's block before the search goes on.
// Unit: this file holds 0x00929F70 IsDummyTypeLegal, 0x0092A0C0 GetDummy and 0x0092A220 MoveToAppropriateDummy; the compiler expands the first in the other two.
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_SCRIPTNAME
#define FABLE_RETAIL_CAISTATEGROUP_APPRENTICEHERO_DUMMY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_ApprenticeHero.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatRandom.h"

inline CCharString CAIStateGroup_ApprenticeHero::GetDummyName(long dummy_type)
{
    switch (dummy_type) {
    case 0: return CCharString("MeleePractice");
    case 1: return CCharString("SkillTarget");
    case 2: return CCharString("WillDummy");
    }
    return CCharString("");
}

// 0x00929F70
bool CAIStateGroup_ApprenticeHero::IsDummyTypeLegal(long dummy_type)
{
    switch (dummy_type) {
    case 0: return !CTCAIScratchpad::PlayerUsingMeleeDummies;
    case 1: return !CTCAIScratchpad::PlayerUsingRangedDummies;
    case 2: return !CTCAIScratchpad::PlayerUsingWillDummies;
    }
    return false;
}

// 0x0092A0C0
bool CAIStateGroup_ApprenticeHero::GetDummy()
{
    long start = GFRandom(3, GetPWorldSeed());
    PDummy = 0;
    long i = 0;
    while (i < 3) {
        for (; i < 3; ++i) {
            Action = (start + i) % 3;
            CTCAIScratchpad* ptc_scratchpad;
            GetCreature().GetTC(&ptc_scratchpad);
            if (IsDummyTypeLegal(Action))
                break;
        }
        if (i == 3)
            break;
        CCharString name = GetDummyName(Action);
        PDummy = GetObjectWithScriptName(name);
        if (PDummy)
            return true;
        ++i;
    }
    return false;
}

// 0x0092A220
bool CAIStateGroup_ApprenticeHero::MoveToAppropriateDummy()
{
    C3DVector position;
    float proximity;
    switch (Action) {
    case 0:
        position = PDummy->GetPos();
        proximity = GFFloatRandom(0.5f, GetPWorldSeed()) + 1.0f;
        break;
    case 1: {
        CThingGameObject* target;
        {
            CCharString name("RangedPractice");
            target = GetObjectWithScriptName(name);
        }
        if (!target)
            return false;
        position = target->GetPos();
        proximity = 0.0f;
        break;
    }
    case 2:
        position = PDummy->GetPos();
        proximity = GFFloatRandom(1.0f, GetPWorldSeed()) + 2.0f;
        break;
    default:
        return false;
    }
    long result;
    do {
        bool reached;
        result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, position, proximity, reached, AI_MOVEMENT_WALKING, true, false, true, 0, true, 0.0f);
        if (IsStopping()) {
            Terminate();
            return false;
        }
        long action = Action;
        CTCAIScratchpad* ptc_scratchpad;
        GetCreature().GetTC(&ptc_scratchpad);
        if (!IsDummyTypeLegal(action))
            return false;
    } while (result == 4);
    return result == 2;
}
