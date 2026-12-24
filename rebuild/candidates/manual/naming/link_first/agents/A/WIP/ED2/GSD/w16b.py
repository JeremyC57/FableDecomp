import os; exec(open(os.environ['L']+'/gsd/base.py').read())
s=head('005bf654'); k=s.index('#include "fable_compiler.h"\n'); c=s[:k]
a=s.index('namespace NInventory {\nclass CCategory { public:'); b=s.index('bool CTCInventoryBase::AddItemToInventory('); loc=s[a:b]
loc=re.sub(r'(?m)^// .*\n','',loc) if 0 else loc
Q='''CCHARSTRING CWIDESTRING DEF_CLASS_BASE CCLASS CDEFSTRINGTABLE CRESOURCELIST CDEFINITIONMANAGER CDEFCLASSBASE_GETSUBDEF_NOINLINE CHEROTITLEDEF CHEROTITLEDEF_TYPENAME CINTELLIGENTPOINTER CTCBASE CTHING CTHING_GETTC_EXPANDED TRADE_COMPONENT_QUERY_PASS33 CTHING_COMPONENT_QUERY_PASS27 CTHING_STATEACCESS CVECTORMAP_LOWERBOUND_SPEED_OWNER CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27 STLP_BITSET_TEST_DECL CTCHERO_TITLE CTCINVENTORYITEM CTCINVENTORYITEM_INVENTORYCATEGORY_MEMBER'''.split()
pre=D(*Q)+I('fable_string.h','engine/ETCInterfaceType.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CHeroTitleDef.h','engine/CTCHero.h','engine/CTCInventoryItem.h','engine/CDefClassBase_GetSubDef.h')+'#pragma optimize("s", on)\n\n'
body='''bool CTCInventoryBase::AddItemToInventory(CThing& item, bool silent, bool fromShop, long price, bool noTutorials)
{
    CDefPointer<const CHeroTitleDef> titleDef;
    if (item.GetPBaseDef()->GetSubDef(&titleDef)) {
        CTCHero* hero;
        if (ParentThing->GetTC(&hero))
            hero->SetTitle(item.GetDefGlobalIndex());
    } else {
        const CTCInventoryItem* inventoryItem = 0;
        item.PeekTC(&inventoryItem);
        CCategory* category = std::find_if(m_categoriesFirst, m_categoriesLast, CIsInventoryCategory(inventoryItem->GetInventoryCategory()));
        if (category->AddItem(item, silent, price)) {
            OnItemAdded(item.GetDefGlobalIndex(), fromShop, noTutorials);
            return true;
        }
    }
    return false;
}
}
'''
open(g('005bf654'),'w').write(c+pre+loc+body)
