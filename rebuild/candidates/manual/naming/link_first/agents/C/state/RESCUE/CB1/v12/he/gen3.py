import os
D=os.environ['L']+'/v12/he/'
M='CTCHeroExperience::'
def d(*x): return ''.join('#define FABLE_RETAIL_%s\n'%i for i in x)
B=['CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE']
V=['CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','EHEROTRAINABLESTATTYPE','CTCHEROEXPERIENCE_STATVECTORS']
SV=V[:4]+['CTCHEROEXPERIENCE_BLOCK_THRESHOLDS','CHEROCOMBATDEF_BLOCK_THRESHOLDS','CHEROSTATSDEF_VECTORS','CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS']
TH=['CCHARSTRING','BASE_OBJECT','CCLASS','CTHING']
def i(*x): return ''.join('#include "%s"\n'%k for k in x)
H=i('engine/ETCInterfaceType.h','engine/CTCHeroExperience.h')
ST=i('engine/CHeroStatsDef.h'); ED=i('engine/CHeroExperienceDef.h')
R={
'004d2f79':(M+'Alloc(CThing& thing) -- a new component for the thing','?Alloc@CTCHeroExperience@@SIPAVCTCBase@@AAVCThing@@@Z','Calls: operator new 0x00BFEA1A, the constructor 0x006D7170.',
 d(*B,'CTCHEROEXPERIENCE_CTOR_IMPLICIT_DTOR','CTCHEROEXPERIENCE_ALLOC')+H+'''
#pragma optimize("s", on)
CTCBase* FABLE_FASTCALL CTCHeroExperience::Alloc(CThing& thing)
{
    return new CTCHeroExperience(thing);
}
'''),
'004d2f96':(M+'StatGetClassTypeName() -- the name "CTCHeroExperience"','?StatGetClassTypeName@CTCHeroExperience@@SI?AVCCharString@@XZ','Calls: CCharString(const char*, long) 0x0099EBF0.',
 d('CCHARSTRING',*B,'CTCHEROEXPERIENCE_CLASSTYPENAME')+i('fable_string.h')+H+'''
namespace {
// Fidelity: scaffolding, not retail: the function stands in the class; taking its address makes the compiler write it out here, as a copy that the linker may pick. Never called.
CCharString (FABLE_FASTCALL* ReferenceStatGetClassTypeName())()
{
    return &CTCHeroExperience::StatGetClassTypeName;
}
}
'''),
'006db510':(M+'GetInterfaceType() const -- the type of the component, 104','?GetInterfaceType@CTCHeroExperience@@UBE?AW4ETCInterfaceType@@XZ','Slot 21 of the class table 0x0125F6C4.',
 d(*B)+H+'''
ETCInterfaceType CTCHeroExperience::GetInterfaceType() const
{
    return TCI_HERO_EXPERIENCE;
}
'''),
'006db520':(M+'GetClassTypeName() const -- the name "CTCHeroExperience"','?GetClassTypeName@CTCHeroExperience@@UBE?AVCCharString@@XZ','Slot 22 of the class table 0x0125F6C4. Calls: CCharString(const char*, long) 0x0099EBF0; StatGetClassTypeName is expanded.',
 d('CCHARSTRING',*B,'CTCHEROEXPERIENCE_CLASSTYPENAME')+i('fable_string.h')+H+'''
CCharString CTCHeroExperience::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
'''),
'006d6370':(M+'IsAbleToBreakDownDoors() const -- a creature that is no child, or any other thing','?IsAbleToBreakDownDoors@CTCHeroExperience@@QBE_NXZ','Calls: CThingCreatureBase::IsChild 0x00661F70.',
 d(*TH,'CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CTHINGCREATUREBASE_ISCHILD',*B,'CTCHEROEXPERIENCE_BREAKDOORS')+i('engine/CThingCreatureBase.h')+H+'''
bool CTCHeroExperience::IsAbleToBreakDownDoors() const
{
    const CThing& thing = GetParentThing();
    if (thing.GetTypeFlags() & 8)
        return !static_cast<const CThingCreatureBase&>(thing).IsChild();
    return true;
}
'''),
'006d63a0':(M+'GetRunningNumHits() const -- the hits counted toward the next multiplier','?GetRunningNumHits@CTCHeroExperience@@QBEJXZ','Calls: __ftol2.',
 d(*V,'CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS')+H+ED+'''
long CTCHeroExperience::GetRunningNumHits() const
{
    float perUnit = PDef->ExperienceMultiplierParamPerUnitComboMultiplier;
    float multiplier = ExperienceMultiplierParam / perUnit + 1.0f;
    float fraction = multiplier - (long)multiplier;
    if (fraction < 0.0f)
        fraction = 0.0f;
    return (long)(fraction / perUnit * 4.0f);
}
'''),
'006d64b0':(M+'GetRoughExperienceLevel() const -- the number of level thresholds that the experience has reached','?GetRoughExperienceLevel@CTCHeroExperience@@QBEJXZ','',
 d(*B,'CREATOR_UPDATE_PASS29','CHEROEXPERIENCEDEF_LEVELTITLES')+i('stlport/fable_containers.h')+H+ED+'''
long CTCHeroExperience::GetRoughExperienceLevel() const
{
    unsigned long level;
    for (level = 0; level < PDef->ExperienceLevelThresholds.size(); ++level)
        if (TotalExperiencePoints < PDef->ExperienceLevelThresholds[level])
            break;
    return level;
}
'''),
'006d6590':(M+'SpendExperience(EHeroExperienceStatCategory category, long amount) -- pays from the points of the category, the rest from the free points','?SpendExperience@CTCHeroExperience@@QAEXW4EHeroExperienceStatCategory@@J@Z','',
 d(*V,'CTCHEROEXPERIENCE_SPENDEXPERIENCE')+H+'''
void CTCHeroExperience::SpendExperience(EHeroExperienceStatCategory category, long amount)
{
    StatExperiencePoints[category] -= amount;
    if (StatExperiencePoints[category] < 0) {
        ExperiencePointsAvailableToSpend += StatExperiencePoints[category];
        StatExperiencePoints[category] = 0;
    }
}
'''),
'006d6f60':(M+'SpendExperience(EHeroTrainableStatType stat, long amount) -- pays from the points of the category of the stat','?SpendExperience@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z','The overload for the category (0x006D6590) and GetCategoryTrainableStatIsIn (0x006D6850) are expanded.',
 d('CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','EHEROTRAINABLESTATTYPE','CTCHEROEXPERIENCE_BLOCK_THRESHOLDS','CTCHEROEXPERIENCE_CATEGORY_BODY','CTCHEROEXPERIENCE_SPENDEXPERIENCE','CHEROSTATSDEF_STATLEVELS','CHEROCOMBATDEF_BLOCK_THRESHOLDS')+H+'''
inline void CTCHeroExperience::SpendExperience(EHeroExperienceStatCategory category, long amount)
{
    StatExperiencePoints[category] -= amount;
    if (StatExperiencePoints[category] < 0) {
        ExperiencePointsAvailableToSpend += StatExperiencePoints[category];
        StatExperiencePoints[category] = 0;
    }
}

void CTCHeroExperience::SpendExperience(EHeroTrainableStatType stat, long amount)
{
    SpendExperience(GetCategoryTrainableStatIsIn(stat), amount);
}
'''),
'006d65e0':(M+'GetSoundRadiusMultiplier() const -- the multiplier for the stealth level','?GetSoundRadiusMultiplier@CTCHeroExperience@@QBEMXZ','Calls: GetTrainableStatLevel 0x006D6520.',
 d(*SV)+H+ST+'''
float CTCHeroExperience::GetSoundRadiusMultiplier() const
{
    return PHeroStatsDef->SoundDistanceMultiplierPerStealthLevel[
        std::min(GetTrainableStatLevel(HERO_STAT_SKILL_STEALTH), (long)PHeroStatsDef->SoundDistanceMultiplierPerStealthLevel.size() - 1)];
}
'''),
'006d6620':(M+'GetVisibilityMultiplier() const -- the multiplier for the stealth level','?GetVisibilityMultiplier@CTCHeroExperience@@QBEMXZ','Calls: GetTrainableStatLevel 0x006D6520.',
 d(*SV)+H+ST+'''
float CTCHeroExperience::GetVisibilityMultiplier() const
{
    return PHeroStatsDef->VisibilityMultiplierPerStealthLevel[
        std::min(GetTrainableStatLevel(HERO_STAT_SKILL_STEALTH), (long)PHeroStatsDef->VisibilityMultiplierPerStealthLevel.size() - 1)];
}
'''),
'006d6660':(M+'GetTotalStatLevel(EHeroExperienceStatCategory category) const -- the sum of the levels of the stats in the category','?GetTotalStatLevel@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z','',
 d(*V,'CTCHEROEXPERIENCE_TOTALSTAT','CHEROSTATSDEF_STATLEVELS')+H+ST+'''
long CTCHeroExperience::GetTotalStatLevel(EHeroExperienceStatCategory category) const
{
    long total = 0;
    for (unsigned int i = 0; i < TrainableStatLevels.size() && i < PHeroStatsDef->StatLevels.size(); ++i) {
        if (PHeroStatsDef->StatLevels[i].ExperienceStat == category)
            total += TrainableStatLevels[i];
    }
    return total;
}
'''),
'006d66e0':(M+'GetTotalStatMaxLevel(EHeroExperienceStatCategory category) const -- the sum of the highest levels of the stats in the category','?GetTotalStatMaxLevel@CTCHeroExperience@@QBEJW4EHeroExperienceStatCategory@@@Z','',
 d(*V,'CTCHEROEXPERIENCE_TOTALSTAT','CHEROSTATSDEF_STATLEVELS')+H+ST+'''
long CTCHeroExperience::GetTotalStatMaxLevel(EHeroExperienceStatCategory category) const
{
    long total = 0;
    const CHeroStatsDef* statsDef = PHeroStatsDef.operator->();
    for (unsigned int i = 0; i < statsDef->StatLevels.size(); ++i) {
        const CAbilityTrackDef& track = statsDef->StatLevels[i];
        if (track.ExperienceStat == category) {
            long maxLevel = (long)track.Abilities.size() - 1;
            if (maxLevel < 0)
                maxLevel = 0;
            total += maxLevel;
        }
    }
    return total;
}
'''),
'006d67b0':(M+'GetCostToUpgradeTrainableStat(EHeroTrainableStatType stat) const -- the cost of the next level, -1 at the highest','?GetCostToUpgradeTrainableStat@CTCHeroExperience@@QBEJW4EHeroTrainableStatType@@@Z','',
 d(*V,'CHEROSTATSDEF_STATLEVELS')+H+ST+'''
long CTCHeroExperience::GetCostToUpgradeTrainableStat(EHeroTrainableStatType stat) const
{
    if ((unsigned long)TrainableStatLevels[stat] < PHeroStatsDef->StatLevels[stat].Abilities.size() - 1)
        return PHeroStatsDef->StatLevels[stat].Abilities[TrainableStatLevels[stat] + 1].ExperienceCost;
    return -1;
}
'''),
'006d73d0':(M+'GetExperienceFallbackMultiplierForMultiplier(long multiplier) const -- the highest fallback multiplier that is not above the given one','?GetExperienceFallbackMultiplierForMultiplier@CTCHeroExperience@@ABEJJ@Z','Calls: GetRunningNumHits 0x006D63A0, std::__find_if 0x006DABE0.',''),
'006d74b0':(M+'GetNextFlourishLevel() const -- the multiplier at which the next flourish comes','?GetNextFlourishLevel@CTCHeroExperience@@ABEJXZ','Calls: GetNextExperienceFallbackMultiplier 0x006D7430, __ftol2.',
 d(*V,'FIRE_RANGED_WEAPON','CDEFPOINTER_RELEASE_POINTEE','CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS','CTCHEROEXPERIENCE_GETPHEROCOMBATDEF','CTCHEROEXPERIENCE_PICKUP_MULTIPLIER')+i('engine/CMainGameComponent.h')+i('engine/ETCInterfaceType.h','engine/CDefPointer.h')+ED+i('engine/CTCHeroExperience.h')+'''
long CTCHeroExperience::GetNextFlourishLevel() const
{
    if (GetPHeroCombatDef()->MeleeFlourishValidOnMultiplierLevelIncrease) {
        CDefPointer<const CHeroCombatDef> combatDef = GetPHeroCombatDef();
        long level = GetExperiencePickUpMultiplier();
        return (level / GetPHeroCombatDef()->MeleeFlourishNumMultiplierLevelsPerFlourish + 1) * combatDef->MeleeFlourishNumMultiplierLevelsPerFlourish;
    }
    return GetNextExperienceFallbackMultiplier();
}
'''),
'006d7570':(M+'OnRegionLoad() -- lowers the multiplier for the new region and starts its timer again','?OnRegionLoad@CTCHeroExperience@@QAEXXZ','Calls: GetActiveComboMultiplierData 0x006D72D0, __ftol2.',
 d('CCHARSTRING',*TH[1:],'STLP_LIST',*B,'CTCHEROEXPERIENCE_ONREGIONLOAD','CTCHEROEXPERIENCE_GETPHEROCOMBATDEF','CTCHEROEXPERIENCE_MULTISTRIKE')+H+ED+i('engine/CMainGameComponent.h')+'''
void CTCHeroExperience::OnRegionLoad()
{
    if (!GetPHeroCombatDef().IsNull()) {
        ExperienceMultiplierParam *= PDef->ExperienceMultiplierRegionChangeMultiplier;
        ExperienceAttenuationTimer = (long)(CMainGameComponent::GetConstantFPS() * GetActiveComboMultiplierData().ExperienceMultiplierNumSecondsForAttenuation);
    }
}
'''),
'006d6ee0':(M+'OnCreate() -- takes the experience definition of the thing and, for a creature, its combat definition','?OnCreate@CTCHeroExperience@@UAEXXZ','Slot 4 of the class table 0x0125F6C4. Calls: CDefClassBase::GetSubDef<CHeroExperienceDef> 0x006DAA90, CThingCreatureBase::GetPHeroCombatDef 0x00663340.',
 d(*TH,'CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CTHINGCREATUREBASE_HEROCOMBATDEF','CTHINGBASEDEF',*B)+i('engine/CThingCreatureBase.h','engine/CThingBaseDef.h')+H+ED+'''
void CTCHeroExperience::OnCreate()
{
    GetParentThing().PeekBaseDef().GetSubDef(&PDef);
    if (GetParentThing().GetTypeFlags() & 8)
        PHeroCombatDef = static_cast<CThingCreatureBase&>(GetParentThing()).GetPHeroCombatDef();
}
'''),
'006d8b50':(M+'SetExperienceStatus(const std::vector<long>& status) -- the totals, the points and the levels from the list, then the abilities','?SetExperienceStatus@CTCHeroExperience@@QAEXABV?$vector@JV?$allocator@J@std@@@std@@@Z','Calls: UpdateAbilitiesForStat 0x006D8170, OnStatLevelChange 0x006D83B0.',
 d(*V,'CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS','CTCHEROEXPERIENCE_UPGRADESTAT')+H+'''
void CTCHeroExperience::SetExperienceStatus(const std::vector<long>& status)
{
    TotalExperiencePoints = status[0];
    ExperiencePointsAvailableToSpend = status[1];
    unsigned int index = 2;
    for (unsigned int i = 0; i < StatExperiencePoints.size(); ++i, ++index)
        StatExperiencePoints[i] = status[index];
    for (unsigned int i = 0; i < TrainableStatLevels.size(); ++i, ++index)
        TrainableStatLevels[i] = status[index];
    for (long stat = 0; stat < NUMBER_OF_TRAINABLE_HERO_STATS; ++stat)
        UpdateAbilitiesForStat((EHeroTrainableStatType)stat, false);
    OnStatLevelChange(false);
}
'''),
'006daa90':('CDefClassBase::GetSubDef<CHeroExperienceDef>(CDefPointer<const CHeroExperienceDef>* def) const -- the experience definition that belongs to this definition','??$GetSubDef@VCHeroExperienceDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCHeroExperienceDef@@@@@Z','Calls: CCharString(const char*, long) 0x0099EBF0, CDefinitionManager::GetPDefFromGlobalIndex 0x009ADA10.',
 d('CCHARSTRING','DEF_CLASS_BASE','CCLASS','BASE_OBJECT','CDEFSTRINGTABLE','CRESOURCELIST','CDEFINITIONMANAGER','CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY','CHEROEXPERIENCEDEF_STATGETTYPENAME')+i('fable_string.h','engine/CDefPointer.h','engine/CDefinitionManager.h','engine/CDefClassBase_GetSubDef.h')+ED+'''
namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared member template, so that this object holds a copy that the linker may pick. Never called.
bool (CDefClassBase::* ReferenceGetSubDefCHeroExperienceDef())(CDefPointer<const CHeroExperienceDef>*) const
{
    return &CDefClassBase::GetSubDef<CHeroExperienceDef>;
}
}
'''),
}
if __name__=='__main__':
    for a,(w,l,c,b) in R.items():
        if b: open(D+'src/%s.cpp'%a,'w').write('// '+w+'\n// Leaf: '+l+'\n'+('// '+c+'\n' if c else '')+b)
    print(' '.join(a for a in R if R[a][3]))
