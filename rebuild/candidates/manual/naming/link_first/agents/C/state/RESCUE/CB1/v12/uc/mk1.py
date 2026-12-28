"""mk1.py: the small description rows on the shared headers; body = HEAD's own text with the shared names"""
import os,glob,re
S=os.environ['S'] if 'S' in os.environ else '/tmp/claude-0/s/912842151751/scratchpad'
U=os.environ['L']+'/v12/uc/'; R=S+'/wt_coord/rebuild/src/compiled/00/'
def head(a):
    s=open(glob.glob(R+'*/*_%s.cpp'%a)[0],encoding='latin-1').read().replace('\r','')
    i=re.search(r'(?m)^(#|class|namespace)',s).start(); return s[:i],s[i:]
def put(a,h,b): open(U+'src/%s.cpp'%a,'w',encoding='latin-1',newline='\n').write(h+b.lstrip('\n'))
MG='''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
'''
INC='''#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CText.h"
'''
for a,c,fn,d,opt,hdr in (
 ('005820e7','CTCInventory','CreateMenuDesc','UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCINVENTORYBASE\n#define FABLE_RETAIL_CTCINVENTORY\n#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS\n#define FABLE_RETAIL_CTCINVENTORY_CONSOLEMENUS\n#define FABLE_RETAIL_CTCINVENTORY_CONSOLEMENU_HELPERS\n','engine/CTCInventory.h'),
 ('00582673','CTCInventory','CreateMenuDescPC','PC_DESCRIPTION','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCINVENTORYBASE\n#define FABLE_RETAIL_CTCINVENTORY\n#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS\n#define FABLE_RETAIL_CTCINVENTORY_PCMENUS\n#define FABLE_RETAIL_CTCINVENTORY_ITEMCATEGORYLIST\n','engine/CTCInventory.h'),
 ('005b358c','CTCInventoryClothing','CreateMenuDesc','UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCINVENTORYBASE\n#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE\n#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN\n#define FABLE_RETAIL_CTCINVENTORYCLOTHING_LISTS\n','engine/CTCInventoryClothing.h'),
 ('005b3613','CTCInventoryClothing','CreateMenuDescPC','PC_DESCRIPTION','#define FABLE_RETAIL_CTCBASE\n#define FABLE_RETAIL_CTCINVENTORYBASE\n#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE\n#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN\n','engine/CTCInventoryClothing.h')):
    h,b=head(a); yoff=''
    put(a,h,opt+MG+yoff+'#pragma optimize("s", on)\n#include "engine/ETCInterfaceType.h"\n#include "engine/CCountedPointer.h"\n#include "'+hdr+'"\n'+INC+'''
CCountedPointer<NUISystem::CComponent> %s::%s(const CCharString& descriptionSymbol)
{
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> description(manager->CreateComponent("%s", false));
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    static_cast<NUISystem::CText*>(description.Get())->SetValue(bank.GetTextBySymbol(descriptionSymbol), true, true);
    return description;
}
'''%(c,fn,d))
