// CAIStateGroup_ButterflyWander::Update() -- fly to a random point near the start position, then idle there one to six times (ST_IDLE), then finish the update
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093D030, 241 bytes (`ret`).
// Callees: CAIStateGroup_FlyingThingBase::GetRandomFlightPos(const C3DVector*, float, C3DVector*, bool) 0x00912700,
// ExecuteFlyingPath(const C3DVector*) 0x009130D0, CAIStateGroupBase::GetPWorldSeed 0x008FCFD0, GFROR13 0x00497890
// (`__fastcall`), CCharString(const char*, long) 0x0099EBF0 ("ST_IDLE" 0x0127138C) / ~CCharString 0x0099EAE0,
// CCreatureAction_PlayAnimation(creature, anim, sound, bool, bool, bool, long, long) 0x008424F0 / ~CCreatureActionBase
// 0x00693EF0, AIAction_PerformActionAndWait 0x0097DB70, CAIStateGroupBase::Terminate 0x008FCF40 (manifest "CXMVPlaybackInfo").
// Shape: the inlined world LCG (`seed = seed * 0x24A1 + 0x24DF`, then GFROR13) `% 6` picks the idle count; the loop
// `for (long i = 0; i <= count; ++i)` keeps i in the frame; each pass builds a named CCharString in its own block
// and the action as an address-of-temporary (the landed 0x00942920 PlayAnimation model), the `!= 2` result in a bool
// declared outside the block (tested after both dtors). The flight-position failure is its own `Terminate(); return;`
// (VC cross-jumps it into the common Terminate call with `mov ecx,esi` hoisted above the `je`).
// Layout: Ego_r.pdb CAIStateGroup_ButterflyWander StartPos +0x24.
// Leaf: ?Update@CAIStateGroup_ButterflyWander@@UAEXXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?Update@CAIStateGroup_ButterflyWander@@QAEXXZ; Update is public virtual in Ego_r + FableWin
//   (retail vftable 0x0128B918 slot 12 = 0x0093D030), so the local model declares it virtual (the base already has the vptr; no layout change).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_PlayAnimation.h"
#include "engine/CAIStateGroup_ButterflyWander.h"

long __fastcall GFROR13(unsigned long value);   // 0x00497890

void CAIStateGroup_ButterflyWander::Update()
{
    C3DVector target;
    if (!GetRandomFlightPos(StartPos, 15.0f, target, true)) {
        Terminate();
        return;
    }
    if (AIAction_RandomFlyToPos(target) == AI_ACTION_FINISHED) {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24a1 + 0x24df;
        *seed = GFROR13(*seed);
        long count = *seed % 6;
        for (long i = 0; i <= count; ++i) {
            bool failed;
            {
                CCharString animation("ST_IDLE");
                failed = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(GetCreature(), animation, CSoundPair(),
                    false, true, false, 0, 0), false) != AI_ACTION_FINISHED;
            }
            if (failed)
                break;
        }
    }
    Terminate();
}
