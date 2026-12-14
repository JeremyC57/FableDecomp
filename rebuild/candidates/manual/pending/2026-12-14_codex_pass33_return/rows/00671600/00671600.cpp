// CThingCreatureDef::Transfer -- Transfer the creature definition fields and normalize navigator types for text persistence.
// Leaf: ?Transfer@CThingCreatureDef@@UAEXAAVCPersistContext@@@Z
// Retail: 0x00671600, 1450 bytes, thiscall.
// Flags: /Gr
#ifndef FABLE_CREATUREDEF_FIXTURE
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGCREATUREDEF_BINARY_MODE
#define FABLE_RETAIL_STLP_SORT2
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CPersistContext.h"

namespace std {
template <class _Tp> struct equal_to {
    equal_to() { }
    bool operator()(const _Tp& __x, const _Tp& __y) const { return __x == __y; }
};
template <class _Tp> inline equal_to<_Tp> __equal_to(_Tp*) { return equal_to<_Tp>(); }
template <class _Tp> inline _Tp* __value_type(const _Tp*) { return (_Tp*)0; }
template <class _ForwardIter, class _BinaryPredicate>
_ForwardIter adjacent_find(_ForwardIter __first, _ForwardIter __last, _BinaryPredicate __binary_pred);                  // 0x00671BB0
template <class _InputIterator, class _ForwardIter, class _BinaryPredicate>
_ForwardIter __unique_copy(_InputIterator __first, _InputIterator __last, _ForwardIter __result,
                           _BinaryPredicate __binary_pred, const forward_iterator_tag&);                                    // 0x00671BE0
template <class _ForwardIter> inline _ForwardIter adjacent_find(_ForwardIter __first, _ForwardIter __last)
{
    return adjacent_find(__first, __last, __equal_to(__value_type(__first)));
}
template <class _InputIter, class _OutputIter>
inline _OutputIter unique_copy(_InputIter __first, _InputIter __last, _OutputIter __result)
{
    if (__first == __last) return __result;
    return __unique_copy(__first, __last, __result, __equal_to(__value_type(__first)), random_access_iterator_tag());
}
template <class _ForwardIter> inline _ForwardIter unique(_ForwardIter __first, _ForwardIter __last)
{
    __first = adjacent_find(__first, __last);
    return unique_copy(__first, __last, __first);
}
}

#endif

#define TRANSFER_FLAG(name, defaultValue) \
    { bool temp = name; persist.Transfer(#name, temp, defaultValue); name = temp; }

void CThingCreatureDef::Transfer(CPersistContext& persist)
{
    CThingBaseDef::Transfer(persist);
    persist.Transfer(StunTimeMin);
    persist.Transfer(StunTimeMax);
    persist.Transfer(StunHealthThreshold);
    persist.Transfer(DazedTimeMin);
    persist.Transfer(DazedTimeMax);
    persist.Transfer(DazedHealthThreshold);
    persist.Transfer(NumSecondsToPersistOnDeath);
    persist.Transfer(MaxSlowWalkingSpeed);
    persist.Transfer(MaxWalkingSpeed);
    persist.Transfer(MaxJoggingSpeed);
    persist.Transfer(MaxRunningSpeed);
    persist.Transfer(MaxPushingSpeed);
    persist.Transfer(MaxFlyingSpeed);
    persist.Transfer(MaxHoverSpeedSlow);
    persist.Transfer(MaxHoverSpeedMedium);
    persist.Transfer(MaxHoverSpeedFast);
    persist.Transfer(SpeedRandomisationFactor);
    persist.Transfer(MaxAcceleration);
    persist.Transfer(HearingRadius);
    persist.Transfer(FOV);
    persist.Transfer(Sex);
    persist.Transfer(CreatureType);
    persist.TransferVector(NavigatorTypes);
    // The nonbinary path also covers MODE_CLEAR.
    if (persist.Mode != CPersistContext::MODE_LOAD_BINARY &&
        persist.Mode != CPersistContext::MODE_SAVE_BINARY) {
        std::sort(NavigatorTypes.begin(), NavigatorTypes.end());
        NavigatorTypes.erase(std::unique(NavigatorTypes.begin(), NavigatorTypes.end()), NavigatorTypes.end());
    }
    persist.Transfer(InitialWeaponDef);
    persist.Transfer(PrimaryMeleeWeaponDef);
    persist.Transfer(SecondaryMeleeWeaponDef);
    persist.Transfer(RangedWeaponDef);
    persist.Transfer(InitialSheathedWeapon);
    persist.Transfer(BrainDef);
    persist.Transfer(CreatureInteractionType);
    persist.Transfer(Property);
    persist.Transfer(Damage);
    persist.Transfer(DamageEffectDef);
    persist.Transfer(StunnedParticle);
    persist.Transfer(Graphic);
    persist.Transfer(EyeGraphic);
    persist.Transfer(DefaultOwner);
    persist.Transfer(ControlledMovementType);
    persist.Transfer(CombatTypeDef);
    persist.Transfer(ResetCombatTypeOnUnsheatheDefaultWeapons);
    persist.Transfer(HeroCombatDef);
    persist.Transfer(HeroCombatPCDef);
    persist.Transfer(CombatDiameter);
    TRANSFER_FLAG(DeferHitsIfBehindHitter, true)
    persist.Transfer(LeaderTypeDef);
    persist.Transfer(RecoverEvadeHitsPercent);
    persist.Transfer(DeadBodyDecayEffect);
    TRANSFER_FLAG(LeaveDeadCreature, false)
    TRANSFER_FLAG(AbleToStrafe, false)
    TRANSFER_FLAG(CreateDummyOnDeath, false)
    TRANSFER_FLAG(ImmuneToAttack, false)
    TRANSFER_FLAG(UseMeleeWeaponAsDefault, true)
    TRANSFER_FLAG(UnsheatheWeaponsAutomatically, true)
    TRANSFER_FLAG(IsWillable, false)
    TRANSFER_FLAG(IsIndestructible, false)
    TRANSFER_FLAG(IsInvulnerableDuringGenericResponse, false)
    TRANSFER_FLAG(IsPushedByExplosions, true)
}

#undef TRANSFER_FLAG
