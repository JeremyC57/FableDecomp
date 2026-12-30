// CAIStateGroup_StealthSeekEnemy::MoveTowardsEnemy(const CTCPerceiveThing* perceive) -- while the seek is still runnable, walk to within 1.5 of the last perceived position, re-issuing the move while it reports "in progress" (4); terminate the state group when the seek stops being runnable or the move fails (1)
// Leaf: ?MoveTowardsEnemy@CAIStateGroup_StealthSeekEnemy@@AAEXPBVCTCPerceiveThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093C7B0, 118 bytes (128 with padding), __fastcall `ret 4`.
// Identity: Ego_r.pdb ?MoveTowardsEnemy@CAIStateGroup_StealthSeekEnemy@@AAEXPBVCTCPerceiveThing@@@Z (private); the only caller is
//   this class's Update 0x0093C948 (landed, where it is declared descriptively as "MoveOrQuit"). The catalog's
//   "CAIStateGroup_StealthSeekEnemy_MoveOrQuit" is descriptive.
// Callees: IsStillRunnable(const CTCPerceiveThing&) const 0x0093C4E0 (landed), CAIStateGroupBase::AIAction_MoveToPosProximity
//   0x0097E890 (repeat mode 2, the C3DVector BY VALUE, radius 1.5f, &arrived, movement type 3, true, false, true, no leader,
//   true, 0.0f -- the landed MinionCuriosity 0x00933A40 signature), CAIStateGroupBase::Terminate 0x008FCF40.
// Layout: Ego_r.pdb CTCPerceiveThing::LastPerceivedPos at +0x20 (C3DVector).
// Shape: a do/while on the move result with the runnable test at its (aligned) head; the not-runnable exit and the
//   `result == AI_ACTION_TERMINATE_PROCESS` tail share one Terminate block (a `while (IsStillRunnable(..))` loop is rotated and duplicates the test).
//   `bool arrived;` is uninitialised and VC homes it in the dead `perceive` argument slot (`lea ecx,[esp+34h]`). The
//   position goes through a named local copy `C3DVector pos = perceive->GetAwarenessPosition();` (user copy constructor): X/Y
//   stay on the FPU stack, Z goes through the local's frame slot, then the by-value argument is built in its slot.
// Classes: the shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_IMPLICIT_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_STEALTHSEEKENEMY_SEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_SEEK_ENEMY_UPDATE_PASS29
#define FABLE_RETAIL_C3DVECTOR
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CAIStateGroup_StealthSeekEnemy.h"

void CAIStateGroup_StealthSeekEnemy::MoveTowardsEnemy(const CTCPerceiveThing* perceive)
{
    bool arrived;
    EAIActionReturn result;
    do {
        if (!IsStillRunnable(*perceive)) {
            Terminate();
            return;
        }
        C3DVector pos = perceive->GetAwarenessPosition();
        result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, pos, 1.5f, arrived, AI_MOVEMENT_WALKING, true, false, true, 0, true, 0.0f);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result == AI_ACTION_TERMINATE_PROCESS)
        Terminate();
}