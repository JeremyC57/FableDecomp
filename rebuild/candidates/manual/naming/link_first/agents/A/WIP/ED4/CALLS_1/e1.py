import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
# 0x00661600 CTCPerceiveThing::IsThingPerceived
for a in ('00665e90','00932990'): ed(a,('CanSeeOrSmellPerceivedThing','IsThingPerceived'))
ed('0093d800',('bool CanSeeOrSmellPerceivedThing();','bool IsThingPerceived() const;'),('CanSeeOrSmellPerceivedThing','IsThingPerceived'))
ed('009444e0',('bool IsThereACratePutDownTask();','bool IsThereACratePutDownTask() const;'))
ed('006e9700',('const CCombatTypeDef* GetCombatTypeDef() const;','const CCombatTypeDef& GetCombatTypeDef() const;'),('*attacked->GetCombatTypeDef()','attacked->GetCombatTypeDef()'))
ed('005580b0',('bool __fastcall AreAllowedToCoexist(long a, long b);','enum EGameAction;\nbool __fastcall AreAllowedToCoexist(EGameAction a, EGameAction b);'),
 ('AreAllowedToCoexist(other.GameAction, Actions.front())','AreAllowedToCoexist((EGameAction)other.GameAction, (EGameAction)Actions.front())'))
ed('006d7cb0',('    long GetAbilityStatType(EHeroAbility ability); ','    EHeroExperienceStatCategory GetAbilityStatType(EHeroAbility ability) const; '),('enum EHeroAbility {','enum EHeroExperienceStatCategory { };\nenum EHeroAbility {'))
ed('008d75d0',('bool __fastcall IsThingCarryingMeleeWeapon(CThing* thing);   // 0x006A15A0\n','#include "engine/CTCCarrying.h"                      // IsThingCarryingMeleeWeapon 0x006A15A0\n'),('IsThingCarryingMeleeWeapon(m_pThing)','CTCCarrying::IsThingCarryingMeleeWeapon(*m_pThing)'))
ed('0064a3c7',('''struct CRetailLongList {                           // VC6 Dinkumware list<long>: one sentinel pointer
    void* head;
    void push_front(const long& value);             // 0x00655ECE
};
''','''#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"               // list<long>::push_front 0x00655ECE
'''),('CRetailLongList OracleSymbols;','std::list<long> OracleSymbols;'))
ed('00658f41',('IS_THING_ALIVE(const CIntelligentPointer<CThingAICreature>& thing);','IS_THING_ALIVE(const T& thing);'),('bool __fastcall IS_THING_ALIVE','template<class T> bool __fastcall IS_THING_ALIVE'))
ed('007a9fe0',('struct CEnvironmentSpellEffects {','namespace NScreenEffect { enum ScreenEffectPriority { }; }\nclass CEnvironmentSpellEffectInterpolator { public:'),('CEnvironmentSpellEffects*','CEnvironmentSpellEffectInterpolator*'),
 ('RadialBlurFadeTo(float strength, long mode,','RadialBlurFadeTo(float strength, NScreenEffect::ScreenEffectPriority priority,'),('RadialBlurFadeTo(PDef->BlurStrength, 2,','RadialBlurFadeTo(PDef->BlurStrength, (NScreenEffect::ScreenEffectPriority)2,'))
