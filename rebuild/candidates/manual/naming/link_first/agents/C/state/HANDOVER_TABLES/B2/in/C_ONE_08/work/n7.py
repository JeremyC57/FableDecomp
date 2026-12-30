from hx import *
# 00890180 .. 00a2d6c0
E('00890180',(re.compile(r'struct CTarget;[^\n]*\n'),''),(re.compile(r'extern void __fastcall Callee[^\n]*\n'),''),('struct CInner {','#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_CANCELRADIALBLURFADE_ONE\n#include "engine/CEnvironmentSpellEffectInterpolator.h"\n\nstruct CInner {'),
 (re.compile(r'\bCTarget\*'),'CEnvironmentSpellEffectInterpolator*'),('Callee(self->World->inner->fld);','self->World->inner->fld->CancelRadialBlurFade();'))
E('0089fe20',(B('struct CTCVillage_Retail {','};\n'),"""#include "engine/EVillageStanceToHero.h"
#define FABLE_RETAIL_CTCVILLAGE_FLAT_SETSTANCETOHERO_ONE
#include "engine/CTCVillage.h"
"""),('t->HasTC(0x22))','t->HasTC(0x22)) {'),('            ((CTCVillage_Retail*)GetTC(t, 0x22))->SetScriptAttitude(attitude);','            CTCVillage* village_tc = (CTCVillage*)GetTC(t, 0x22);\n            switch (attitude) {\n            case SCRIPT_VILLAGE_ATTITUDE_0: village_tc->SetStanceToHero(VILLAGE_STANCE_NEUTRAL); break;\n            case SCRIPT_VILLAGE_ATTITUDE_1: village_tc->SetStanceToHero(VILLAGE_STANCE_HOSTILE); break;\n            case SCRIPT_VILLAGE_ATTITUDE_2: village_tc->SetStanceToHero(VILLAGE_STANCE_FRIENDLY); break;\n            }\n        }'))
E('008d8ea0',(re.compile(r'    CCombatantInfo\* GetCombatantInfo\(const CThingCreatureBase\* thing\);'),'    const CCombatantInfo& GetCombatantInfo(const CThingCreatureBase& creature) const;'),
 ('CCombatantInfo* info = combatManager->GetCombatantInfo(PCreature);','const CCombatantInfo* info = &combatManager->GetCombatantInfo(*PCreature);'))
E('008e0780',('    unsigned char _body[0xa4];','    bool HasPerformedAction() const;       // 0x006925A0\n    unsigned char _body[0xa4];'),(re.compile(r'(virtual ~CCombatActionBase\(\);[^\n]*\n)    bool HasPerformedAction\(\) const;[^\n]*\n'),'    virtual ~CCombatActionBase();\n'))
IT='''namespace std {
template <class T1, class T2> struct pair;
template <class T> struct _Const_traits;
template <class V, class Traits> struct _Rb_tree_iterator;
}
typedef std::pair<unsigned __int64 const, CThingCreatureBase*> CAttackerEntry;
'''
def it(a,node,*more):
    E(a,(re.compile(r'struct CAttackerIterator \{'),IT+'template <> struct std::_Rb_tree_iterator<CAttackerEntry, std::_Const_traits<CAttackerEntry> > {'),
      (re.compile(r'    CAttackerIterator\(%s\* node\) :'%node),'    _Rb_tree_iterator(%s* node) :'%node),
      ('const CAttackerIterator& o','const _Rb_tree_iterator& o'),('    CAttackerIterator& operator++();','    _Rb_tree_iterator& operator++();'),
      (re.compile(r'\nstruct CAttackerMap \{'),'\ntypedef std::_Rb_tree_iterator<CAttackerEntry, std::_Const_traits<CAttackerEntry> > CAttackerIterator;\nstruct CAttackerMap {'),*more)
it('00979910','CAttackerNode')
it('008e7040','SAttackerNode',('    CCombatManager* GetCombatManager() const;','    const CCombatManager& GetCombatManager() const;'),
 ('    CCombatantInfo* GetCombatantInfo(const CThingCreatureBase* thing);','    const CCombatantInfo& GetCombatantInfo(const CThingCreatureBase& creature) const;'),
 ('CCombatantInfo* info = creature->GetCombatManager()->GetCombatantInfo(creature);','const CCombatantInfo* info = &creature->GetCombatManager().GetCombatantInfo(*creature);'),
 (re.compile(r'class CTCHeroStats \{[^\n]*\n'),'#define FABLE_RETAIL_CTCHEROEXPERIENCE_FLAT_GETEXPERIENCEPICKUPMULTIPLIER_ONE\n#include "engine/CTCHeroExperience.h"\n'),(re.compile(r'\bCTCHeroStats\b'),'CTCHeroExperience'),('stats->GetComboMultiplier()','experience->GetExperiencePickUpMultiplier()'),
 ('bool IsMetBy(const CTCHeroExperience* stats) const;','bool IsValid(const CTCHeroExperience& experience) const;'),('StatsNeeded.IsMetBy(stats)','StatsNeeded.IsValid(*experience)'),
 ('CTCHeroExperience* stats;','CTCHeroExperience* experience;'),('GetInterface(&stats, 0x68)','GetInterface(&experience, 0x68)'))
E('00917130',(re.compile(r'struct CThingCreature : CThing \{'),'@@'),(re.compile(r'@@[^;]*;[^\n]*\n\};'),'#define FABLE_RETAIL_CTHINGPHYSICAL\n#define FABLE_RETAIL_CTHINGGAMEOBJECT\n#define FABLE_RETAIL_CTHINGCREATUREBASE\n#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION\nclass CAnimationEntry;\n#include "engine/CThingCreatureBase.h"'),
 (re.compile(r'\bCThingCreature\*'),'CThingCreatureBase*'),
 (re.compile(r'\n    CThing\* GetPLogPile\(\);'),'\nprivate:\n    class CThingObject* GetPNearestFreeLogPile() const;'),('    CThing* GetPBonfire();','    class CThingObject* GetPNearestBonfire() const;'),
 (re.compile(r'(\n    virtual void Update\(\);)'),'\npublic:\n    virtual void Update();'),('CThing* pile = GetPLogPile();','CThing* pile = (CThing*)GetPNearestFreeLogPile();'),('        PBrain->PCreature->GetAnimFromName(HOLDING_LOG_ANIM_NAME, 0);','        (void)&PBrain->PCreature->GetAnimFromName(HOLDING_LOG_ANIM_NAME, 0);'),('CThing* fire = GetPBonfire();','CThing* fire = (CThing*)GetPNearestBonfire();'))
T('00a2d6c0',d('CCHARSTRING STLP_MAP STLP_SET CMESHBANKSTATEBLOCK CMESHBANKSTATEBLOCK_CLODSTATEBLOCK_ASSIGN_ONE')+i('CMeshBankStateBlock')+'''
void CMeshBankStateBlock::Set(const CBankStateBlock* block)
{
    const CMeshBankStateBlock* other = static_cast<const CMeshBankStateBlock*>(block);
    State = other->State;
    LODState = other->LODState;
    AnimationState = other->AnimationState;
}
''',"CMeshBankStateBlock::Set(const CBankStateBlock* block) -- copy another block's state: the plain state at +0x04, the LOD state at +0x14 (0x00A2CF50) and the animation state's bone set at +0x28 (0x006B9E00)",drop=('Callees:',))
