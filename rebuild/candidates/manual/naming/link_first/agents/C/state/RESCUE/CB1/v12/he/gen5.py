import os
from gen3 import d,i
D=os.environ['L']+'/v12/he/'
T=['CCHARSTRING','CCLASS','BASE_OBJECT','DEF_CLASS_BASE','CTCBASE','CTHING','CTHING_GETTC_EXPANDED']
CR=['CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CTHINGCREATUREBASE_HEROCOMBATDEF']
X=['CTCHEROEXPERIENCE','EHEROTRAINABLESTATTYPE']
b0=open(D+'orig/006d8170.cpp').read()
R={
'007475c0':('CTCHearabilityManager::GetSoundRadiusWithModifiers() const -- the sound radius of the hero with the stealth multiplier','?GetSoundRadiusWithModifiers@CTCHearabilityManager@@QBEMXZ','Calls: CTCHeroExperience::GetSoundRadiusMultiplier 0x006D65E0, CVectorMap::lower_bound 0x004365B0.',
 d(*T,*X,'CTCHEROEXPERIENCE_STATVECTORS','CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS','CTCHEROSTATS','CTCHEROSTATS_SERIALISE')+i('fable_string.h','engine/ETCInterfaceType.h','engine/CThing.h','engine/CTCBase.h','engine/CTCHeroExperience.h','engine/CTCHeroStats.h')+'''
class CTCHearabilityManager : public CTCBase {
public:
    float GetSoundRadiusWithModifiers() const;
};

float CTCHearabilityManager::GetSoundRadiusWithModifiers() const
{
    float multiplier = 1.0f;
    const CTCHeroExperience* experience;
    if (GetParentThing().PeekTC(TCI_HERO_EXPERIENCE, &experience))
        multiplier = experience->GetSoundRadiusMultiplier();
    const CTCHeroStats* stats;
    if (GetParentThing().PeekTC(TCI_HERO_STATS, &stats))
        return stats->SoundRadiusMultiplier * multiplier;
    return multiplier;
}
'''),
'00789d90':('GetAccuracyPercentageFromThingAtBuildUpTime(const CThing& thing, CDefPointer<const CHeroCombatDef> def, float buildUpTime) -- the accuracy of a shot from the stat and the time of aiming','?GetAccuracyPercentageFromThingAtBuildUpTime@','A function of the unit alone. Calls: GetTrainableStatLevel 0x006D6520, GetTrainableStatMaxLevel 0x006D6770, CVectorMap::lower_bound 0x004365B0.',
 d(*T,*X,'FIRE_RANGED_WEAPON')+i('fable_string.h','engine/ETCInterfaceType.h','engine/CThing.h','engine/CTCBase.h','engine/CTCHeroExperience.h','engine/CHeroCombatDef.h')+'''
namespace {
float FABLE_FASTCALL GetAccuracyPercentageFromThingAtBuildUpTime(const CThing& thing, CDefPointer<const CHeroCombatDef> def, float buildUpTime)
{
    float statFraction = 1.0f;
    const CTCHeroExperience* experience;
    if (thing.PeekTC(TCI_HERO_EXPERIENCE, &experience))
        statFraction = (float)experience->GetTrainableStatLevel(HERO_STAT_SKILL_ACCURACY) / (float)experience->GetTrainableStatMaxLevel(HERO_STAT_SKILL_ACCURACY);
    float accuracy = (def->RangedAccuracyPercentWithStats.LowValue
                      + (def->RangedAccuracyPercentWithStats.HighValue - def->RangedAccuracyPercentWithStats.LowValue) * statFraction)
                     * (def->RangedAccuracyPercentFractionWithBuildup.LowValue
                        + (def->RangedAccuracyPercentFractionWithBuildup.HighValue - def->RangedAccuracyPercentFractionWithBuildup.LowValue) * buildUpTime);
    return std::min(accuracy, 100.0f);
}
}

// Fidelity: scaffolding, not retail: keeps the function of the unit in the object.
float (FABLE_FASTCALL* ReferenceGetAccuracyPercentageFromThingAtBuildUpTime)(const CThing&, CDefPointer<const CHeroCombatDef>, float) = GetAccuracyPercentageFromThingAtBuildUpTime;
'''),
'00688c90':('CInputProcessTargetLockCycleTargets::AddToInterface(CInputProcessManager& manager) -- takes the threshold for a click from the combat definition of the hero','?AddToInterface@CInputProcessTargetLockCycleTargets@@UAE_NAAVCInputProcessManager@@@Z','Slot 1. Calls: CPlayer::PeekPControlledCreature 0x00487DD0, GetPHeroCombatDef 0x00663340, CInputProcessGameBase::AddToInterface.',
 d(*T,*CR,'CTHINGPLAYERCREATURE','FIRE_RANGED_WEAPON','PLAYER','PLAYER_CONTROLLEDCREATURE','INPUTPROCESS','CAINPUTPROCESS_ADDTOINTERFACE','CAINPUTPROCESS_INIT','INPUTPROCESS_VTABLE')+i('fable_string.h','engine/CThing.h','engine/CThingCreatureBase.h','engine/CThingPlayerCreature.h','engine/CPlayer.h','engine/CHeroCombatDef.h','engine/CInputProcessTargetLockCycleTargets.h')+'''
extern bool g_targetLockAllowPulsesOnly;                                 // 0x013BA8B0

bool CInputProcessTargetLockCycleTargets::AddToInterface(CInputProcessManager& manager)
{
    LastButtonPressure = 0.0f;
    ClickAcceptancePulseTimer = -1;
    AllowPulsesOnly = g_targetLockAllowPulsesOnly;
    CDefPointer<const CHeroCombatDef> def;
    const CThingPlayerCreature* creature = MyPlayer->PeekPControlledCreature();
    if (creature && !creature->IsDead()) {
        def = creature->GetPHeroCombatDef();
        ButtonPressureThresholdForClick = def->TargetingPressureFractionThresholdForToggle;
    } else {
        ButtonPressureThresholdForClick = 0.75f;
    }
    bool added = CInputProcessGameBase::AddToInterface(manager);
    return added;
}
'''),
}
if __name__=='__main__':
    for a,(w,l,c,b) in R.items(): open(D+'src/%s.cpp'%a,'w').write('// '+w+'\n// Leaf: '+l+'\n'+('// '+c+'\n' if c else '')+b)
    print(' '.join(R))
