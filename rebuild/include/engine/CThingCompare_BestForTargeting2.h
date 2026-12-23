// Retail opt-in (Codex pass21): FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST exposes original targeting helpers; row00804020 retains both-PDB/donor/native proof.
#ifndef FABLE_ENGINE_CTHINGCOMPARE_BESTFORTARGETING2_H
#define FABLE_ENGINE_CTHINGCOMPARE_BESTFORTARGETING2_H
// Retail opt-in (Codex pass 17): original class, both PDB signatures and raw type records.
#include "engine/NPlayerTargeting.h"
#include "engine/CVectorCompare_BestForTargeting.h"
class CThingCompare_BestForTargeting2 {
public:
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
 // Original copy constructor is compiler-generated (__that).
 CThingCompare_BestForTargeting2(const CThing& hero,const C3DVector& pos,const C3DVector& line,float enemy,float angle,float dist,float short_factor,float short_falloff):Hero(hero),VectorCompare(pos,line,angle,dist,short_factor,short_falloff),EnemyPreferenceFactor(enemy){}
 void SetAsTargetCompareInXYPlane(){VectorCompare.SetAsTargetCompareInXYPlane();}
#endif
#ifdef FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
    // FableWin tc_targeting_spirit.obj 0272CDE0. Retail takes the two pointers at 007F9F00.
    bool operator()(const CThing*, const CThing*) const;
#endif
#ifdef FABLE_RETAIL_TARGETING_COMPARATOR_OUT_OF_LINE_COPY
    // Both PDBs name the original copy. Retail 007FA230 calls its out-of-line owner at 007F9730.
    CThingCompare_BestForTargeting2(const CThingCompare_BestForTargeting2&);
#endif
 bool operator()(const NPlayerTargeting::CTargetPoint&,const NPlayerTargeting::CTargetPoint&) const;
private:
 float GetThingCompareMultiplier(const CThing*) const;
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
 const CThing& Hero;
#else
 CThing* Hero;
#endif
 CVectorCompare_BestForTargeting VectorCompare;
#ifdef FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
 const float EnemyPreferenceFactor;
#else
 float EnemyPreferenceFactor;
#endif
};
#ifdef FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES
// Opt-in (home 0x007F9E70, the unit of 0x008098B0, and the CThing* sorts): GetThingCompareMultiplier visible as an inline (COMDAT)
// definition, kept out of line, as retail calls it. Both PDBs have it, from two different objects (Ego_r tc_targeting_spirit.obj, FableWin
// tc_targeting_player.obj), so it stood in the header. Needs FABLE_RETAIL_CTHING, _CTHING_GETTC_EXPANDED, _CTCTARGETED, _CTCENEMY_QUERIES
// and _IS_THING_ALIVE.
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCEnemy.h"
#include "engine/ThingAlive.h"
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
inline float CThingCompare_BestForTargeting2::GetThingCompareMultiplier(const CThing* thing) const                       // 0x007F9E70
{
    if (!IS_THING_ALIVE(thing))
        return 0.0f;
    const CTCTargeted* targeted;
    if (thing->PeekTC(&targeted) && (targeted->GetTargetingFlags() & 4))
        return 0.1f;
    if (CTCEnemy::AreThingsEnemies(*Hero, *thing))
        return EnemyPreferenceFactor;
    return 1.0f;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
#ifdef FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY
// Opt-in (rows 0x007FA450, 0x007FAA20, 0x007FAC80; needs FABLE_RETAIL_TARGETING_THING_POINTER_ORDER): the landed 0x007F9F00 body, which
// the CThing* sorts expand. The two multipliers are computed and not used in this build.
inline bool CThingCompare_BestForTargeting2::operator()(const CThing* a, const CThing* b) const
{
    float multiplierA = GetThingCompareMultiplier(a);
    float multiplierB = GetThingCompareMultiplier(b);
    const C3DVector& posB = b->GetPos();
    const C3DVector& posA = a->GetPos();
    float valueA = VectorCompare.GetCompareValueForPoint(posA);
    float valueB = VectorCompare.GetCompareValueForPoint(posB);
    if (valueA > valueB)
        return true;
    return false;
}
#endif
#endif
#endif
