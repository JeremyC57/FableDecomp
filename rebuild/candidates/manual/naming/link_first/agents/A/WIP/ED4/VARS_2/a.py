"""0x013B86A0 CMainGameComponent::PMainGameComponent through the shared header"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
fresh('00541f20','005dc230','0073a690','0095e790','006e2dc0')
M='#define FABLE_RETAIL_CMAINGAMECOMPONENT\n'; I='#include "engine/CMainGameComponent.h"\n'
t,n=rd(path('00541f20')); t=re.sub(r'struct Game \{.*\n',M+'#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK\n'+I,t,count=1); t=re.sub(r'extern Game\* Game_013b86a0;.*\n','',t,count=1); t=t.replace('Game_013b86a0->GetTextDataBank()->','CMainGameComponent::Get()->GetTextBank().').replace('Game_013b86a0','CMainGameComponent::Get()'); wr(path('00541f20'),t,n)
B='''#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_BULLETTIME_CONST
#define FABLE_RETAIL_CBULLETTIMEMANAGER
#define FABLE_RETAIL_CBULLETTIMEMANAGER_INTERPOLATE
#define FABLE_RETAIL_CBULLETTIMEMANAGER_SLOWDOWNMULTIPLIER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#include "fable_string.h"
#include "engine/CWorld.h"
#include "engine/CBulletTimeManager.h"
#include "engine/CMainGameComponent.h"
'''
for a in ('005dc230','0073a690'):
    t,n=rd(path(a)); i=t.index('struct CBulletTime {'); j=t.index('extern CApplication*'); j=t.index('\n',j)+1; t=t[:i]+B+t[j:]
    t=re.sub(r'class CBulletTimeManager \{ public:.*\n','',t,count=1)
    t=t.replace('CBulletTime* bulletTime = g_pApplication->m_pGame->m_pBulletTime;','CBulletTimeManager& bulletTime = CMainGameComponent::Get()->GetWorld().GetBulletTimeManager();').replace('bulletTime->IsActive()','bulletTime.IsBulletTimeActive()').replace('reinterpret_cast<const CBulletTimeManager*>(bulletTime)->Get','bulletTime.Get')
    wr(path(a),t,n)
t,n=rd(path('0095e790')); i=t.index('class CEngine\n'); j=t.index('extern CEngine*'); j=t.index('\n',j)+1
t=t[:i]+M+'#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER\n#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER\n'+I+t[j:]; t=t.replace('g_pEngine->GetPlayerManager()->','CMainGameComponent::Get()->GetPlayerManager().'); wr(path('0095e790'),t,n)
t,n=rd(path('006e2dc0')); i=t.index('class CWorld { public:\n'); j=t.index('GetCurrentServerFrame() const; };'); j=t.index('\n',j)+1
t=t[:i]+M+'#define FABLE_RETAIL_CMAINGAMECOMPONENT_SERVERFRAME_OUTOFLINE\n'+I+t[j:]; t=t.replace('reinterpret_cast<const CMainGameComponent*>(g_pWorld)->','CMainGameComponent::Get()->'); wr(path('006e2dc0'),t,n)
