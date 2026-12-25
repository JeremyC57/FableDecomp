
SW='#define FABLE_RETAIL_CCREATUREACTION_SITDOWN\n#define FABLE_RETAIL_CCREATUREACTION_SITDOWN_IMPLICIT_DTOR\n#define FABLE_RETAIL_VT_CCREATUREACTION_SITDOWN\n'
P1=PRE.replace('#define FABLE_RETAIL_KRAKEN_ROAR\n','')+'#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR\n'; I1='#include "fable_string.h"\n#include "stlport/fable_containers.h"\n#include "engine/CThingCreatureBase.h"\n#include "engine/CSoundPair.h"\n#include "engine/CCreatureActionBase.h"\n#include "engine/CCreatureAction_SitDown.h"\n'
put('008ab9d0',head('008ab9d0','??0CCreatureAction_SitDown@@QAE@AAVCThingCreatureBase@@ABVCAnimationEntry@@V?$CCountedPointer@VCModeSitBase@NCreatureMode@@@@@Z')+P1+SW+I1+"""
CCreatureAction_SitDown::CCreatureAction_SitDown(CThingCreatureBase& creature, const CAnimationEntry& animation, CCountedPointer<NCreatureMode::CModeSitBase> sitMode)
    : CCreatureActionBase(creature, -1.0f, 0.0f, animation, CSoundPair(), 0, 1)
    , PSitMode(sitMode)
{
}
""")
put('008ae2a0',head('008ae2a0','?Clone@CCreatureAction_SitDown@@UBEPAVCCreatureActionBase@@XZ')+'#define FABLE_RETAIL_CCREATUREACTIONBASE_COPYCTOR\n#define FABLE_RETAIL_CCOUNTEDPOINTER_COPY_DECL_ONLY\n'+P1+SW+I1+"""
CCreatureActionBase* CCreatureAction_SitDown::Clone() const
{
    return new CCreatureAction_SitDown(*this);
}
""")
