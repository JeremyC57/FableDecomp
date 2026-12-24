import os; exec(open(os.environ['L']+'/gsd/base.py').read())
put('005bf654',D(*'''CCHARSTRING CWIDESTRING DEF_CLASS_BASE CCLASS CDEFSTRINGTABLE CRESOURCELIST CDEFINITIONMANAGER CDEFCLASSBASE_GETSUBDEF_NOINLINE CHEROTITLEDEF CHEROTITLEDEF_TYPENAME CINTELLIGENTPOINTER CTCBASE CTHING CTHING_GETTC_EXPANDED CTHING_HASTC_MATERIALISED CTHING_STATEACCESS CVECTORMAP_LOWERBOUND_SPEED_OWNER CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27 STLP_BITSET_TEST_DECL CTCHERO_TITLE CENGINEPERSISTENTPRIMITIVEBASE CTCINVENTORYBASE CTCINVENTORYBASE_VTABLE CTCINVENTORYBASE_CONFISCATED INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22 CCATEGORY_ITEMQUERIES CCATEGORY_ADDITEM_THING CTCINVENTORYITEM CTCINVENTORYITEM_INVENTORYCATEGORY_MEMBER STLP_FIND_IF_INPUT STLP_FIND_IF_CALLED_PASS23'''.split())+I('fable_string.h','engine/ETCInterfaceType.h','engine/CThing.h','engine/CThingBaseDef.h','engine/CHeroTitleDef.h','engine/CTCHero.h','engine/NInventory_CTCInventoryBase.h','engine/CTCInventoryItem.h','engine/CDefClassBase_GetSubDef.h','stlport/fable_algorithm.h')+'''#pragma optimize("s", on)

namespace NInventory {
bool CTCInventoryBase::AddItemToInventory(CThing& item, bool add_selected, bool add_quick_access, long price_bought_for, bool silent)
{
    CDefPointer<const CHeroTitleDef> title_def;
    if (item.GetPBaseDef()->GetSubDef(&title_def)) {
        CTCHero* ptc_hero;
        if (GetParentThing().GetTC(&ptc_hero))
            ptc_hero->SetTitle(item.GetDefGlobalIndex());
    } else {
        const CTCInventoryItem* ptc_item = 0;
        item.PeekTC(&ptc_item);
        CCategory* category = std::find_if(Categories.begin(), Categories.end(), CIsInventoryCategory(ptc_item->GetInventoryCategory()));
        if (category->AddItem(item, add_selected, price_bought_for)) {
            OnItemAdded(item.GetDefGlobalIndex(), add_quick_access, silent);
            return true;
        }
    }
    return false;
}
}
''')
