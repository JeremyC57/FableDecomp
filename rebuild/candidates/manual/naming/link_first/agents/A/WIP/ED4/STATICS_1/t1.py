"""trial of the static pairs: writes one text in both rows"""
import sys,os; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
G='#include "fable_compiler.h"\n#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS\n#include "engine/ETCInterfaceType.h"\n#include "engine/CTCAIScratchpad.h"\n\nstd::map<CCharString, std::vector<CCharString> > CTCAIScratchpad::%s;   // 0x%s\n'
T={('0121f1a0','01229d00'):G%('GossipVillages','013BAE50'),
('0121f1e0','01229d60'):G%('GossipFactions','013BAE5C'),
('0121e070','012292e0'):'#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CCREATUREACTIONBASE\n#define FABLE_RETAIL_CCREATUREACTIONBASE_REGISTEREDACTIONS\n#include "engine/CCreatureActionBase.h"\n\nstd::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase> > CCreatureActionBase::RegisteredActions;   // 0x013BA8C8\n',
('0121f430','01229e80'):'#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_AVOID_REGION_FRAME_PASS29\n#include "engine/CTCAvoidRegionExit.h"\n\nstd::map<CThing*, float> CTCAvoidRegionExit::DistMap;   // 0x013BAF00\n',
('0121ae40','012290c0'):'#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR\n#define FABLE_RETAIL_CIVCOUNTEDPOINTER\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_ANIMCOMPONENT\n#include "engine/CAnimationEntry.h"\n\nstd::map<CCharString, CIVCountedPointer<CAnimComponentBase> > CAnimationEntry::RegisteredComponentsByToken;   // 0x013B8C1C\n',
('0121e440','01229560'):'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CSYMBOLMAP\n#include "fable_string.h"\n#define FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE\n#include "engine/NAnimationEvents_CManager.h"\n\nCCountedPointer<NAnimationEvents::CManager> NAnimationEvents::PGameEventManager;   // 0x013BABB4\n',
('0121e450','012295a0'):'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CSYMBOLMAP\n#include "fable_string.h"\n#define FABLE_RETAIL_NANIMATIONEVENTS_EVENTMANAGERS_INLINE\n#include "engine/NAnimationEvents_CManager.h"\n\nCCountedPointer<NAnimationEvents::CManager> NAnimationEvents::PSoundEventManager;   // 0x013BABBC\n',
('0121a6d0','01228e50'):'#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/NUISystem_CScrollBar.h"\nstd::list<NUISystem::CHoverable*> NUISystem::CHoverable::GAlreadyHovered;   // 0x013B8AD4\n',
('012244e0','0122ac30'):'namespace NParticleEngine { class CAEnvironmentInteraction; }\n#include "engine/CCountedPointer.h"\nnamespace NParticleEngine {\nCCountedPointer<CAEnvironmentInteraction> PEnvironmentInteraction;   // 0x013D2E2C\n}\n',
}
for (i,d),t in T.items():
    for a,leaf in ((i,'_$E1'),(d,'_$E2')):
        fresh(a); wr(path(a),'// Leaf: %s\n'%leaf+t,'\n')
