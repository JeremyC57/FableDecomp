import re
exec(open(__import__('os').environ['L']+'/v12/uc/mk1.py').read().split('for a,c,fn')[0])
ST='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_CTCINVENTORYSTATS_PERSONALITY
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#pragma optimize("s", on)
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryStats.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CText.h"
'''
for a,fn,p in ('005ccf0e','CreateTitle','UI'),('005ccffc','CreateTitlePC','PC'):
    h,b=head(a)
    put(a,h,ST+'''
void CTCInventoryStats::%s(const CWideString& text, NUISystem::CComponent* parent, bool statTitle)
{
    CCharString definition("%s_STATS_PERSONALITY_STAT_TITLE");
    if (!statTitle)
        definition = "%s_STATS_PERSONALITY_VIEWPORT_TEXT2";
    CCountedPointer<NUISystem::CComponent> title(NUISystem::CManager::GetInstance()->CreateComponent(definition, false));
    static_cast<NUISystem::CText*>(title.Get())->SetValue(text, true, true);
    parent->AddChild(title);
}
'''%(fn,p,p))
TR='''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_BUYITEMPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_TRADEDESCRIPTION
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CLOTHING_TREE_ITERATOR_SPEED_PASS33
#pragma optimize("s", on)
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCInventoryTrade.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CViewport.h"

'''
for a in '005ae6af','005ae9de','005aeaee':
    h,b=head(a); i=b.index('void CTCInventoryTrade::'); ex='\n'.join(re.findall(r'(?m)^namespace \{ extern CCharString .*$',b))
    t=b[i:].rstrip()+'\n'
    t=t.replace('NUISystem::DELETION_METHOD_1','NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE').replace('(NUISystem::CViewport*)','static_cast<NUISystem::CViewport*>(',1)
    t=re.sub(r'static_cast<NUISystem::CViewport\*>\((.*?)\);',r'static_cast<NUISystem::CViewport*>(\1));',t,1,re.S)
    t=t.replace('->AddChild(','->AddChildDynamically(')
    put(a,h,TR+ex+'\n\n'+t)
