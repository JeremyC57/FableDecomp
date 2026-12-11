#ifndef FABLE_ENGINE_CTHINGCOMPARE_BESTCREATURETOATTACK_H
#define FABLE_ENGINE_CTHINGCOMPARE_BESTCREATURETOATTACK_H
// Original complete PDB records in both Ego_r and FableWin; native007f6200 layout/calls.
class CThing;class CThingCreatureBase;
class CThingCompare_BestCreatureToAttack {
public:
 CThingCompare_BestCreatureToAttack(CThingCreatureBase const & p0, CThing const * p1, float p2, float p3, float p4, float p5):Targeter(p0){PCurrentBestTargetForAttack=p1;PreferPlayerWeight=p2;PreferNonCombatantsWeight=p3;PreferLastAttackerWeight=p4;PreferCurrentBestEnemyWeight=p5;}
#if defined(FABLE_RETAIL_TARGET_COMPARE_VALUE_PASS32) || defined(FABLE_RETAIL_TARGET_COMPARE_OPERATOR_PASS32)
 template<class T> float GetCompareValueForThing(T& thing) const;
#endif
 template<class T> T* operator()(T*,T*)const;
private:
 CThingCreatureBase const & Targeter;
 CThing const * PCurrentBestTargetForAttack;
 float PreferPlayerWeight;
 float PreferNonCombatantsWeight;
 float PreferLastAttackerWeight;
 float PreferCurrentBestEnemyWeight;
};
#ifdef FABLE_RETAIL_TARGET_COMPARE_OPERATOR_PASS32
template<class T> T* CThingCompare_BestCreatureToAttack::operator()(T* thing1, T* thing2) const {
    if ((!thing1 || thing1->IsDead()) && (!thing2 || thing2->IsDead()))
        return 0;
    if (!thing1 || thing1->IsDead())
        return thing2;
    if (!thing2)
        return thing1;
    if (GetCompareValueForThing(*thing1) > GetCompareValueForThing(*thing2))
        return thing1;
    return thing2;
}
#endif
#ifdef FABLE_RETAIL_TARGET_COMPARE_VALUE_PASS32
template<class T> float CThingCompare_BestCreatureToAttack::GetCompareValueForThing(T& thing) const {
    CThingCreatureBase* pcreature_base = 0;
    if (thing.GetTypeFlags() & 8)
        pcreature_base = GFDebugPDynamicCast(&thing, (CThingCreatureBase*)0);
    float seperation = (thing.GetPos() - Targeter.GetPos()).GetMagnitude2D();
    float ret_val = 1.0f / (1.0f + GFRoot(seperation));
    if (thing.IsPlayerCharacter())
        ret_val *= PreferPlayerWeight;
    if (pcreature_base && !pcreature_base->IsInMeleeAsAttacked())
        ret_val *= PreferNonCombatantsWeight;
    if (pcreature_base && Targeter.GetPLastAttackedByCreature() == pcreature_base)
        ret_val *= PreferLastAttackerWeight;
    if (PCurrentBestTargetForAttack && PCurrentBestTargetForAttack == &thing)
        ret_val *= PreferCurrentBestEnemyWeight;
    return ret_val;
}
#endif
#endif
