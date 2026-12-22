// CAIStateGroup_MinionGuardFollowPlayer::IsRunnable() -- at most once per second: a village guard follows the hero
// Leaf: ?IsRunnable@CAIStateGroup_MinionGuardFollowPlayer@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090C1A0, length 293 bytes (+ int3 padding).
// Callees: CWorld::GetFrame @ 0x0049D870 (x2), CWorld::GetCurrentPlayer @ 0x0049D9D0 (the world at +0x24 of the
// global @ 0x013B86A0), CPlayer::GetPControlledCreature @ 0x00487DC0, CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface: 0x23 = CTCVillager bit 3 of +0x24), GFGetPVillageInterface @ 0x007EE540 (x2; manifest
// "IS_THING_ALIVE<...>" is propagated), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the village's +0xbd guard
// pointer), CThing::GetPosition @ 0x004C73D0, CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000,
// CThingSearchTools::GetPBestThing<CThingFilter_HasTC, CThingCompare_Nearest, CThingAICreature> @ 0x0065F744, own
// virtual slot 14 (+0x38, IsStillRunnable(bool)). Global: the frame-rate long @ 0x01375550.
// Shape: the frame gate is unsigned (`jbe`); the HasTC test is part of the alive condition and the villager is
// then looked up unconditionally; the nearest-thing compare holds a by-value copy of the hero position.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_HASTC_AICREATURE_SIZE_BODY
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_GUARDFOLLOW
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/ThingAlive.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/CAIStateGroup_MinionGuardFollowPlayer.h"

bool CAIStateGroup_MinionGuardFollowPlayer::IsRunnable()
{
    if (FrameToNextCheckIsRunnable > (unsigned long)CWorld::GetFrame())
        return false;
    const CThingPlayerCreature* phero = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    CTCVillageMember* ptc_village_member;
    if (IS_THING_ALIVE(phero) && GetCreature().GetTC(&ptc_village_member)) {
        if (ptc_village_member->GetPVillage() && !IS_THING_ALIVE(ptc_village_member->GetPVillage()->GetGuardFollowingPlayer())) {
            CThingAICreature* pnearest_guard;
            PeekThingSearchTools().GetPBestThing(CThingFilter_HasTC((ETCInterfaceType)0xb4), CThingCompare_Nearest(phero->GetPos()), &pnearest_guard);
            if (pnearest_guard == &GetCreature() && IsStillValidInternal(true))
                return true;
        }
    }
    FrameToNextCheckIsRunnable = CWorld::GetFrame() + CMainGameComponent::GetConstantFPS();
    return false;
}
