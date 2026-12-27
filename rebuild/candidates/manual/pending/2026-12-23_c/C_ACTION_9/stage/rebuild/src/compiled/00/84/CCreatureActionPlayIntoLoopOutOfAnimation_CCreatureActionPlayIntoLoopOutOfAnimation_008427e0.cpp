// CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase&, const CCharString&, const CCharString&, const CCharString&, float, bool, long, long) -- the timed-loop form: the base action on the "into" animation (speeds -1 / 1, empty sound pair), stage 0, no loop count, copies of the loop / out-of names, and the finish frame = now + frames-per-second * loop time (the time is then cleared)
// Leaf: ??0CCreatureAction_PlayIntoLoopOutOfAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@11M_NJJ@Z
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008427E0, 200 bytes, thiscall, `ret 20h`, returns this. Vtable 0x01273B2C.
// Identity (proven): Ego_r.pdb donor order has four ctors of this class, 0x0051CC50 (..11J_NJJ, the landed 0x00842740),
//   0x0051CCF0 (..11M_NJJ), 0x0051CDD0 (private ..1JM_NJJ) and 0x0051CE90 (private .._NJJ, the landed 0x00842960); retail keeps
//   that order (0x00842740, 0x008427E0, 0x008428B0, 0x00842960). This body stores its fifth argument into the float
//   AmountOfTimeToLoop (+0xB0) and scales it by an fild'ed long: the M form. Both rows store vtable 0x01273B2C.
// Callees: CCreatureActionBase::GetRandomAnimFromName 0x006924B0 (protected static __fastcall), CCreatureActionBase::
//   CCreatureActionBase(CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::CCharString(const CCharString&) 0x0099EC30 (x2), CWorld::GetFrame() 0x0049D870 (static __fastcall:
//   Ego_r/FableWin ?GetFrame@CWorld@@SIJXZ, donor-adjacent to GetFrameAsString as retail 0x0049D870 / 0x0049D880), _ftol2.
// Globals: 0x01375550, the game's frames-per-second long (descriptive name; no PDB data symbol).
// Layout: Ego_r.pdb members Stage / NumberOfTimesToLoop / AmountOfTimeToLoop / FrameToFinish / UseAnimationMovement /
//   LoopAnimName / OutOfAnimName at PDB +0xB4.., 0xC lower in retail (CCreatureActionBase is 0xA8 bytes here).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CCREATUREACTION_PLAYINTOLOOPOUTOFANIMATION_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CCreatureAction_PlayIntoLoopOutOfAnimation.h"
CCreatureAction_PlayIntoLoopOutOfAnimation::CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner,
        const CCharString& intoAnimName, const CCharString& loopAnimName, const CCharString& outOfAnimName,
        float amountOfTimeToLoop, bool useAnimationMovement, long c, long d)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, intoAnimName), CSoundPair(), c, d)
    , Stage(STAGE_INTO)
    , NumberOfTimesToLoop(0)
    , AmountOfTimeToLoop(amountOfTimeToLoop)
    , UseAnimationMovement(useAnimationMovement)
    , LoopAnimName(loopAnimName)
    , OutOfAnimName(outOfAnimName)
{
    long framesPerSecond = CMainGameComponent::GetConstantFPS();
    FrameToFinish = (long)(framesPerSecond * AmountOfTimeToLoop + CWorld::GetFrame());
    AmountOfTimeToLoop = 0;
}
