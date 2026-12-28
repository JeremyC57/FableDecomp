// CAIStateGroup_ReactToDeadLeader::Update() -- while the enemy lives: ask the creature's navigation component for the nearest flee position 20 units from the enemy, run there (re-issuing while the move is pending, the state is not stopping, the enemy lives and the frame budget lasts), forget the enemy when the move did not succeed or once it is more than 20 units away; then Terminate()
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetMagnitudeSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095E470, length 608 bytes (+ int3 padding), plain `ret` (virtual), `and esp,-8` frame.
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
// CThingCreatureBase::PeekPos @ 0x006A4D00, CTCCreatureNavigation::GetNearestFleePosition @ 0x006CB840,
// AIAction_MoveToPosProximity @ 0x0097E890, IsStopping @ 0x008FD010, CThing::PeekPos @ 0x004C73D0, Terminate @ 0x008FCF40.
// Data: the frame budget TOTAL_FRAMES_TO_RUN (was g_scaled_013bb738) @ 0x013BB738; 400.0f @ 0x0125D824; 20.0f / 1.0f immediates.
// Layout: shared headers (PBrain +4; brain PCreature +0x18; PEnemy +0x14 CIntelligentPointer<CThingCreatureBase>, FramesRunning +0x1c;
// thing presence bits +0x20, interface map +0x44; interface 7 = CTCCreatureNavigation).
// Shape: the navigation lookup inlines the vector-map lower_bound (len/2 halving) on the word-local HasTC; the enemy is cleared
// through an 8-byte intelligent-pointer temporary inside the loop (the `and esp,-8` frame); lower_bound copies `first` into
// the walking pointer after the length; `reached` sits in its own block around the do-loop (shares the HasTC byte slot).
// NF51 (round 7): the AI state-group base comes from the shared engine/CAIStateGroupBase.h (was a local CAIStateGroupBase model
// with long / bool* / CThing* parameters): the callee 0x0097E890 is the protected
// ?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z
// (Ego_r.pdb / FableWin.pdb; header _MEMBERS + _AIACTIONS + _MOVETOPOSPROXIMITY) with the Ego_r enums of engine/fable_ai_action_enums.h.
// Inline-budget: FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND -- retail expands the component search at 0x0095E4B5..0x0095E502; with the out-of-line body the row calls 0x0040F020 (570 bytes)
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_KID_EVADE_PASS23
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUP_REACTTODEADLEADER_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_REACTTODEADLEADER_IMPLICIT_CTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_ReactToDeadLeader.h"

namespace { extern const long TOTAL_FRAMES_TO_RUN; }                  // 0x013BB738 frame budget

void CAIStateGroup_ReactToDeadLeader::Update()
{
    while (IS_THING_ALIVE(PEnemy)) {
        CTCCreatureNavigation* navigation;
        GetCreature().GetTC(TCI_NAVIGATION, &navigation);
        C3DVector fleePos;
        if (!navigation->GetNearestFleePosition(PEnemy.Get()->PeekPos(), 20.0f, fleePos))
            break;
        EAIActionReturn result;
        {
            bool reached = false;
            do {
                result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, fleePos, 1.0f, reached, AI_MOVEMENT_RUNNING, true, false, true, 0, true, 0.0f);
                ++FramesRunning;
            } while (!IsStopping() && IS_THING_ALIVE(PEnemy) && FramesRunning < TOTAL_FRAMES_TO_RUN && result == 4);
        }
        if (result != 2)
            PEnemy = CIntelligentPointer<CThingCreatureBase>(0);
        if (!IsStopping() && IS_THING_ALIVE(PEnemy) && FramesRunning < TOTAL_FRAMES_TO_RUN) {
            const CThing* creature = &GetCreature();
            const CThing* enemy = PEnemy.Get();
            if ((enemy->GetPos() - creature->GetPos()).GetSquaredMagnitude() > 400.0f)
                PEnemy = CIntelligentPointer<CThingCreatureBase>(0);
        }
    }
    Terminate();
}
