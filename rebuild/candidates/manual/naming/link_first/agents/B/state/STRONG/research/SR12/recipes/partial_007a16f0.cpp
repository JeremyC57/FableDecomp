// Leaf: ?InitialiseBeams@CTCWillLightning@@AAEXXZ
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREABODY
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#define FABLE_RETAIL_NCREATUREMODE_LIGHTNINGABLE
#define FABLE_RETAIL_NTARGETING_MELEE
#define FABLE_RETAIL_CTCWILLLIGHTNING_FRAMEUPDATE
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_FRAMEUPDATE
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_SETASPICKUPNEWLOCKTARGET
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_IsTargetable.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CFilter_Bind4.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCWillLightning.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/ThingAlive.h"
#include "engine/GFRandom.h"
#include "engine/GFFloatRandom.h"
#include "engine/CTCEnemy.h"
#include "engine/NCreatureMode.h"
#include "engine/NTargeting.h"
#include "engine/CThingCompare_NearestToPos.h"


#pragma auto_inline(off)
bool CTCWillLightning::GetTargets(std::list<CCountedPointer<CLightningBeam> >& beams, long max_beams, CThing* source,
                                  std::list<CThing*>& targets, float damage_per_hit, float decapitation_time, float delay,
                                  bool retarget_beams)
{
    float area = m_fAreaEffect;
    C2DBoxI box(source->GetPos().ToC2DCoordI(), (long)area);
    std::vector<CThing*> things;
    CThing* target = 0;
    if (ParentThing->GetType() == 2 && source == m_cbpPlayer.Get()) {
        CTCTargetingBase* targeting;
        m_cbpPlayer->GetTC(&targeting);
        CThing* targeted = targeting->GetPTargetedThing();
        if (!IS_THING_ALIVE(targeted))
            return false;
        if ((targeted->GetTypeFlags() & 8) && !NTargeting::IsThingVulnerableToMeleeStrikesFromThing(*targeted, *m_cbpPlayer.Get()))
            return false;
        if (!NCreatureMode::IsLightningable(*targeted))
            return false;
        target = targeted;
    }
    if (source == m_cbpPlayer.Get()) {
        if (IS_THING_ALIVE(PTargetOverride))
            things.push_back(PTargetOverride.Get());
        else if (IS_THING_ALIVE(target))
            things.push_back(target);
        else
            return false;
    } else {
        GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(box,
            GFFilter_Bind4(CThingFilter_IsNot(*source), CThingFilter_IsNot(*m_cbpPlayer.Get()), CThingFilter_IsTargetable(false, true),
                           CThingFilter_In2DRange(source->GetPos(), area)), things);
    }
    std::sort(things.begin(), things.end(), CThingCompare_NearestToPos(source->GetPos()));
    bool result = false;
    for (std::vector<CThing*>::iterator it = things.begin(); it != things.end(); ++it) {
        CThing* thing = *it;
        bool already_targeted = false;
        for (std::list<CThing*>::iterator t = targets.begin(); t != targets.end(); ++t) {
            if (*t == thing) {
                already_targeted = true;
                break;
            }
        }
        if (NCreatureMode::IsUnderground(*thing))
            continue;
        if (!NCreatureMode::IsLightningable(*thing))
            continue;
        if (thing != target && !CTCEnemy::AreThingsEnemies(*ParentThing, *thing))
            continue;
        if (IS_THING_ALIVE(target) && target != thing && CTCEnemy::AreThingsEnemies(*target, *thing))
            continue;
        if (already_targeted)
            continue;
        if (retarget_beams) {
            for (std::list<CCountedPointer<CLightningBeam> >::iterator b = beams.begin(), end = beams.end(); b != end; ++b) {
                result = true;
                (*b)->m_tcpTarget = thing;
                (*b)->m_tcpHome = source;
                (*b)->m_fDamagePerHit = damage_per_hit;
                (*b)->m_fDecapitationTime = GFFloatRandom(1.0f, GetWorld().GetWorldSeed()) + decapitation_time;
                (*b)->m_fDelay = delay;
                (*b)->m_fActivationTime = m_fActivationTime;
                (*b)->m_fDeActivationTime = m_fDeActivationTime;
                (*b)->PDef = m_lspDef;
                (*b)->m_OnhitEveryFrame = m_OnhitEveryFrame + GFRandom(m_OnhitEveryFrame, GetWorld().GetWorldSeed());
                (*b)->m_bTemporary = false;
                (*b)->m_nFrameCount = -1;
                targets.push_back(thing);
            }
        } else if (beams.size() < (unsigned long)max_beams) {
            CCountedPointer<CLightningBeam> beam(new CLightningBeam(source, thing));
            beam->m_fDamagePerHit = damage_per_hit;
            beam->m_fDecapitationTime = GFFloatRandom(1.0f, GetWorld().GetWorldSeed()) + decapitation_time;
            beam->m_fDelay = delay;
            beam->m_fActivationTime = m_fActivationTime;
            beam->m_fDeActivationTime = m_fDeActivationTime;
            beam->PDef = m_lspDef;
#pragma inline_depth(0)
            long onhit_every_frame = GFRandom(m_OnhitEveryFrame, GetWorld().GetWorldSeed()) + m_OnhitEveryFrame;
#pragma inline_depth()
            beam->m_OnhitEveryFrame = onhit_every_frame;
#pragma inline_depth(0)
            beams.push_back(beam);
#pragma inline_depth()
            targets.push_back(thing);
            result = true;
#pragma inline_depth(0)
        }
#pragma inline_depth()
    }
    return result;
}
#pragma auto_inline(on)

static FABLE_FORCEINLINE bool IsRightHanded(long weapon_state, bool left_hand_anim)
{
    switch (weapon_state) {
    case 0: return !left_hand_anim;
    case 1: return false;
    case 2: return true;
    }
    return true;
}

void CTCWillLightning::InitialiseBeams()                               // 0x007A16F0
{
    std::list<CThing*> targets;
    CThing* parent = ParentThing;
    if (GetTargets(m_lbBeams, m_nMaxMainBeams, parent, targets, m_fDamagePerHit, m_fMainBeamDecapitationTime, 0.0f, !m_lbBeams.empty())) {
        for (std::list<CCountedPointer<CLightningBeam> >::iterator it = m_lbBeams.begin(); it != m_lbBeams.end(); ++it) {
            CCountedPointer<CLightningBeam> beam = *it;
            beam->m_bMainBeam = true;
            beam->m_bRightHand = IsRightHanded(*(long*)WeaponState, LeftHandAnim);
            CThing* target = beam->m_tcpTarget.Get();
            GetTargets(beam->m_lChildren, m_nMaxSubBeams, target, targets, m_fSubBeamDamagePerHit, m_fSubBeamDecapitationTime, m_fSubBeamDelay, false);
            beam->Activate();
        }
        BeamsInitialised = true;
        CTCTargetingPlayer* targeting;
        if (ParentThing->GetType() == 2 && ParentThing->GetTC(&targeting))
            targeting->SetAsPickUpNewLockTarget();
    }
}
