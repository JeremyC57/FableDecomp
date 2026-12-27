import os,re
from gen3 import d,i
D=os.environ['L']+'/v12/he/'; G=[]
SD=['DEF_CLASS_BASE','CHEROSTATSDEF_VECTORS','CHEROSTATSDEF_DEF_OVERRIDES']
CO=i('stlport/fable_containers.h','engine/CAppearanceModifierScalingDef.h','engine/CAbilityTrackDef.h','engine/CHeroStatsDef.h')
T=open(D+'orig/00479cba.cpp').read(); T=T[T.index('void CHeroStatsDef::Transfer'):].rstrip()+'\n'
R={
'0045619e':('CHeroStatsDef::~CHeroStatsDef() -- frees the tables, then the base class','??1CHeroStatsDef@@UAE@XZ','Calls: free 0x00BFEA14, ~vector 0x004533E3 and 0x00453406, ~CParentDefClassBase 0x00430300. No class table is stored: the compiler writes the destructor.',
 d(*SD,'STLP_DESTROY_DISPATCH_FORCEINLINE','STLP_DESTROY_AUX_FASTCALL_DECL')+'#pragma optimize("s", on)\n'+CO+'''
// Fidelity: scaffolding, not retail: a destruction by name makes the compiler write the destructor out.
void DestroyOne(CHeroStatsDef* def)
{
    def->CHeroStatsDef::~CHeroStatsDef();
}
'''),
'0047812d':('CHeroStatsDef::Copy(const CDefClassBase* other) -- the assignment of the whole definition','?Copy@CHeroStatsDef@@UAEXPBVCDefClassBase@@@Z','Slot 19 of the class table 0x012339DC. Calls: the assignment 0x00478132 (a jump).',
 d(*SD,'STLP_VECTOR_ASSIGN')+'#pragma optimize("s", on)\n'+CO+'''
void CHeroStatsDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CHeroStatsDef&>(*other);
}
'''),
'00478132':('CHeroStatsDef::operator=(const CHeroStatsDef&) -- the assignment, member by member','??4CHeroStatsDef@@QAEAAV0@ABV0@@Z','Both PDBs mark it compiler-generated. Calls: CParentDefClassBase::operator= 0x00431ED0, vector assignments 0x0047832D, 0x00454886, 0x0045EF2D, 0x0047857D.',
 d(*SD,'STLP_VECTOR_ASSIGN')+'#pragma optimize("s", on)\n'+CO+'''
namespace {
// Fidelity: scaffolding, not retail: a use makes the compiler write the assignment out. Never called.
void AssignOne(CHeroStatsDef& to, const CHeroStatsDef& from) { to = from; }
}
'''),
'00479cba':('CHeroStatsDef::Transfer(CPersistContext& context) -- reads or writes every member','?Transfer@CHeroStatsDef@@UAEXAAVCPersistContext@@@Z','Slot 18 of the class table 0x012339DC.',
 '#pragma optimize("s", on)\n'+d(*SD)+i('stlport/fable_containers.h','engine/CAppearanceModifierScalingDef.h','engine/CAbilityTrackDef.h','engine/CPersistContext.h','engine/CHeroStatsDef.h')+'\n'+T),
'004f9145':('CHeroExperienceDef::Copy(const CDefClassBase* other) -- the assignment of the whole definition','?Copy@CHeroExperienceDef@@UAEXPBVCDefClassBase@@@Z','Slot 19 of the class table 0x0124390C. Calls: the assignment 0x004F914A (a jump).',
 '#pragma optimize("s", on)\n'+d('DEF_CLASS_BASE','CCHARSTRING','CDEFSTRINGTABLE','CATTACKHISTORYCOMBO','CHEROEXPERIENCEDEF_TRANSFER','STLP_VECTOR_ASSIGN','CHEROEXPERIENCEDEF_DEF_OVERRIDES')+i('stlport/fable_map.h','engine/CHeroExperienceDef.h')+'''
void CHeroExperienceDef::Copy(const CDefClassBase* other)
{
    *this = static_cast<const CHeroExperienceDef&>(*other);
}
'''),
'006d8d00':('CTCHeroExperience::AddSuccessfulStrikeWithHitParams(const CHitParameters& params) -- counts a strike for every kind of damage','?AddSuccessfulStrikeWithHitParams@CTCHeroExperience@@QAEXABVCHitParameters@@@Z','Calls: AddSuccessfulStrikeOfType 0x006D8790.',
 d('CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','CTCHEROEXPERIENCE_MULTISTRIKE','CTCHEROEXPERIENCE_STRIKEOFTYPE','CTCHEROEXPERIENCE_STRIKEWITHHITPARAMS','CHITPARAMETERS_DAMAGEMAP','CWORLD','STLP_LIST','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27')+i('engine/ETCInterfaceType.h','engine/CTCHeroExperience.h','engine/CThing.h','engine/CHitParameters.h')+'''
void CTCHeroExperience::AddSuccessfulStrikeWithHitParams(const CHitParameters& params)
{
    for (std::map<EDamageAttribute, float>::const_iterator it = params.GetDamageMap().begin(); it != params.GetDamageMap().end(); ++it)
        AddSuccessfulStrikeOfType(it->first, it->second, params.IsBlockCounter() || params.IsKnockDown() || params.IsFlourish());
}
'''),
'006d7e70':('CTCHeroExperience::OnComboMultiplierDecrease() -- the flourish is lost','?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ','Calls: CTCCombat::SetMeleeFlourishValid 0x00733E10, CVectorMap::lower_bound 0x0040F020.',
 d('CCHARSTRING','CDEFSTRINGTABLE','BASE_OBJECT','CCLASS','CTHING','CTHING_GETTC_EXPANDED','CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','CTCHEROEXPERIENCE_MULTISTRIKE','CTCHEROEXPERIENCE_COMBODECREASE','CTCCOMBAT','COMBAT_SETSTRUCK_PASS29','CCOMBATABILITY','CCOMBATABILITYDATA','CCOUNTEDPOINTER','CINTELLIGENTPOINTER','CWORLD','STLP_LIST','STLP_MULTIMAP_CONSTFIND')+i('engine/ETCInterfaceType.h','engine/CThing.h','engine/ECombatAbilityDataType.h','engine/ECombatAbilityInterfaceType.h','engine/EWeaponClass.h','engine/CHitParameters.h','engine/CTCCombat.h','engine/CTCHeroExperience.h')+'''
void CTCHeroExperience::OnComboMultiplierDecrease()
{
    CTCCombat* combat;
    GetParentThing().GetTC(TCI_COMBAT, &combat);
    combat->SetMeleeFlourishValid(false);
}
'''),
'006d8bf0':('CTCHeroExperience::GetOnHitSound() const -- the sound for the intensity of the hit','?GetOnHitSound@CTCHeroExperience@@QBE?AVCCharString@@XZ','Calls: GetOnHitSoundIntensity 0x006D86D0, CDefString::operator CCharString.',
 d('CCHARSTRING','CDEFSTRINGTABLE','STLP_VECTOR','STLP_MAP','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','CATTACKHISTORYCOMBO','CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','CTCHEROEXPERIENCE_STATVECTORS','CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS','CTCHEROEXPERIENCE_ONHITSOUND','CHEROEXPERIENCEDEF_TRANSFER')+i('fable_string.h','engine/ETCInterfaceType.h','engine/CTCHeroExperience.h','engine/CHeroExperienceDef.h')+'''
CCharString CTCHeroExperience::GetOnHitSound() const
{
    long intensity = GetOnHitSoundIntensity();
    for (std::map<long, CDefString>::const_iterator it = PDef->SoundIntensityThresholds.begin(); it != PDef->SoundIntensityThresholds.end(); ++it) {
        if (intensity <= it->first)
            return CCharString(it->second);
    }
    return CCharString(PDef->SoundIntensityThresholds.begin()->second);
}
'''),
'00851b50':('CHeroAbilityStatPackage::IsValid(const CTCHeroExperience& experience) const -- every stat of the hero reaches its threshold','?IsValid@CHeroAbilityStatPackage@@QBE_NABVCTCHeroExperience@@@Z','Calls: GetTrainableStatLevel 0x006D6520.',
 d('CCHARSTRING','STLP_MAP','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','EHEROTRAINABLESTATTYPE','CCREATUREDEF_TRANSFER')+i('engine/ETCInterfaceType.h','engine/CTCHeroExperience.h','engine/CHeroAbilityStatPackage.h')+'''
bool CHeroAbilityStatPackage::IsValid(const CTCHeroExperience& experience) const
{
    for (std::map<EHeroTrainableStatType, long>::const_iterator it = StatThresholds.begin(); it != StatThresholds.end(); ++it) {
        long threshold = it->second;
        if (experience.GetTrainableStatLevel(it->first) < threshold)
            return false;
    }
    return true;
}
'''),
'00851bd0':('CHeroAbilityStatWeight::GetParameter(const CTCHeroExperience& experience) const -- the weighted mean of the levels of the stats, each as a fraction of its highest level','?GetParameter@CHeroAbilityStatWeight@@QBEMABVCTCHeroExperience@@@Z','Calls: GetTrainableStatLevel 0x006D6520, GetTrainableStatMaxLevel 0x006D6770.',
 d('CCHARSTRING','STLP_MAP','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','CTCBASE','DEF_CLASS_BASE','CTCHEROEXPERIENCE','EHEROTRAINABLESTATTYPE','CCREATUREDEF_TRANSFER')+i('engine/ETCInterfaceType.h','engine/CTCHeroExperience.h','engine/CHeroAbilityStatWeight.h')+'''
extern const float DELTA_NOTIONAL_ZERO;                                  // 0x0129BA3C

float CHeroAbilityStatWeight::GetParameter(const CTCHeroExperience& experience) const
{
    float totalWeight = 0.0f;
    float total = 0.0f;
    for (std::map<EHeroTrainableStatType, float>::const_iterator it = StatWeights.begin(); it != StatWeights.end(); ++it) {
        EHeroTrainableStatType stat = it->first;
        float weight = it->second;
        float level = (float)experience.GetTrainableStatLevel(stat);
        total += level / experience.GetTrainableStatMaxLevel(stat) * weight;
        totalWeight += weight;
    }
    if (totalWeight < DELTA_NOTIONAL_ZERO)
        return 0.0f;
    return total / totalWeight;
}
'''),
}
if __name__=='__main__':
    for a,(w,l,c,b) in R.items(): open(D+'src/%s.cpp'%a,'w').write('// '+w+'\n// Leaf: '+l+'\n'+('// '+c+'\n' if c else '')+b)
    print(' '.join(R))
