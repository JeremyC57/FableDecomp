import re,os
exec(open(os.environ['L']+'/v12/uc/mk1.py').read().split('for a,c,fn')[0])
h,b=head('006276f0'); i=b.index('CComponent* CTCQuickAccessMenu::GetItemsListUI'); t=b[i:].rstrip()+'\n'
C={'0':'UI_INVENTORY_CATEGORY_TROPHIES','1':'UI_INVENTORY_CATEGORY_POTIONS','2':'UI_INVENTORY_CATEGORY_GIFTS','3':'UI_INVENTORY_CATEGORY_PRODUCE','4':'UI_INVENTORY_CATEGORY_OTHER'}
for k,v in C.items(): assert 'case %s:'%k in t; t=t.replace('case %s:'%k,'case %s:'%v)
t=re.sub(r'(?m)^        case (\w+): (\w+)\.push_back\(items\[i\]\); break;$',r'''        case \1: {
            const std::pair<long, long>& item = items[i];
#pragma inline_depth(0)
            \2.push_back(item);
#pragma inline_depth()
            break;
        }''',t); assert t.count('inline_depth(0)')==5
t=t.replace('CItemVector','std::vector<std::pair<long, long> >')
put('006276f0',h,'''#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_QUICKACCESSMENU_ACTIVATE_PASS27
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CMANAGER
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"

using namespace NUISystem;

'''+t+'''// VC7.1 gives template members the state at the end of the file: the pointer's members are size-shaped in Fable.exe.
#pragma optimize("y", off)
#pragma optimize("s", on)
''')
