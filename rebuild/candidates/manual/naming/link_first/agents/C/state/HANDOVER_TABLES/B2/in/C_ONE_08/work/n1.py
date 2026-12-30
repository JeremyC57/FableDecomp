from hx import *
DQ='template <class T> class allocator;\n'
E('0059525d',('template <class T> class deque {',DQ+'template <class T, class A = allocator<T> > class deque {'),
 ('template <class K, class T> class map {\npublic:\n    typedef pair<const K, T> value_type;\n    typedef _Rb_tree_iterator<value_type> iterator;','''template <class T> struct less;
template <class T> struct _Select1st;
template <class K, class V, class S, class C, class A> class _Rb_tree {
public:
    typedef _Rb_tree_iterator<V> iterator;'''),
 ('    void clear();\n};\n','''    void clear();
};
template <class K, class T> class map : public _Rb_tree<K, pair<const K, T>, _Select1st<pair<const K, T> >, less<K>, allocator<pair<const K, T> > > {
};
'''))
T('005bc729',SZ+d('NINVENTORY_CITEM_QUESTFLAG CITEM_ISQUESTPERSISTENT_DECL')+i('CItem')+'''
bool NInventory::CItem::IsQuestPersistent() const
{
    if (PPerItemData_Data)
        return PPerItemData_Data->QuestPersistent || PPerItemData_Data->QuestPersistentRefCount > 0;
    return true;
}
''')
INV='DEF_CLASS_BASE CINTELLIGENTPOINTER CTCBASE CTCINVENTORYBASE CTCINVENTORYBASE_CONFISCATED INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22 '
IB=i('NInventory_CTCInventoryBase')
T('005bc7a6',SZ+d(INV+'CCATEGORY_SETQUESTPERSISTENT NINVENTORY_CITEM_QUESTPERSISTENT_ONE')+IB+'''
void NInventory::CCategory::SetQuestPersistentFlagForItems(bool flag)
{
    for (unsigned long i = 0; i < ItemsInCategory.size(); ++i) {
        if (!ItemsInCategory[i].IsSlotEmpty())
            ItemsInCategory[i].SetQuestPersistentFlag(flag);
    }
}
''')
T('005bc988',d(INV+'CCATEGORY_GETHIGHLIGHTEDITEM')+IB+'''
long NInventory::CCategory::GetHighlightedItem() const
{
    if (HighlightedItemIndex >= 0)
        return ItemsInCategory[HighlightedItemIndex].ItemType;
    return 0;
}
''','NInventory::CCategory::GetHighlightedItem() const -- the definition index of the highlighted item, 0 without one')
E('005bf4ed',(B('struct CTCInventoryBase_Retail {','};\n'),''),('protected:\n    virtual void OnItemReturnedToInventory','protected:\n    void UpdateItemStatsForThing(const CThing& item);\n    virtual void OnItemReturnedToInventory'),('reinterpret_cast<CTCInventoryBase_Retail*>(this)->',''))
T('005bf97d',SZ+d(INV+'CCATEGORY_GETALLNONEMPTYINVENTORYITEMSINCATEGORY_ONE NINVENTORY_CITEM_QUESTPERSISTENT_ONE STLP_VECTOR_PUSHBACK_OUTOFLINE')+IB+'''
void NInventory::CCategory::GetAllNonEmptyInventoryItemsInCategory(std::vector<CItem>& items, bool includeAll) const
{
    for (std::vector<CItem>::const_iterator it = ItemsInCategory.begin(); it < ItemsInCategory.end(); ++it) {
        if (!it->IsSlotEmpty()) {
            if (includeAll || it->IsQuestPersistent())
                items.push_back(*it);
        }
    }
}
''')
T('005bfa44',SZ+d(INV+'CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22 CCATEGORY_GETALLNONEMPTYINVENTORYITEMSINCATEGORY_ONE')+IB+'''
void NInventory::CTCInventoryBase::GetAllNonEmptyInventoryItems(std::vector<CItem>& items, bool includeAll) const
{
    for (std::vector<CCategory>::const_iterator it = Categories.begin(); it != Categories.end(); ++it)
        it->GetAllNonEmptyInventoryItemsInCategory(items, includeAll);
}
''')
T('005c30d3','#include "fable_compiler.h"\n'+SZ+d('CCHARSTRING CWIDESTRING DEF_CLASS_BASE CTCBASE CTHING CINTELLIGENTPOINTER CINTELLIGENTPOINTER_DEREFERENCE CTCINVENTORYBASE CTCINVENTORYBASE_CONFISCATED CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22 CTCINVENTORYWEAPONS_METHODS')+i('fable_string.h CThing CDefPointer CTCInventoryWeapons')+'''
template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x004CC340

void CTCInventoryWeapons::RefreshActiveWeaponData() const
{
    CTCInventoryWeapons* self = const_cast<CTCInventoryWeapons*>(this);
    if (IS_THING_ALIVE(PActiveMeleeWeapon))
        self->UpdateItemStatsForThing(*PActiveMeleeWeapon.Get());
    if (IS_THING_ALIVE(PActiveRangedWeapon))
        self->UpdateItemStatsForThing(*PActiveRangedWeapon.Get());
}
''')
VM='CDEFSTRINGTABLE CCHARSTRING ANIMCOMPONENT DEF_CLASS_BASE CIVCOUNTEDPOINTER '
E('005dedc0',(B('template <class K, class V> struct SPair {','};'),'namespace std { template <class K, class V> struct pair { K first; V second; }; }'),('SPair<K, V>','std::pair<K, V>'),
 ('template <class T, class C> void __fastcall sort(T* first, T* last, C comp);','namespace std { template <class I, class C> void __fastcall sort(I first, I last, C comp); }'),('        sort(','        std::sort('))
T('005e3d70',d(VM+'STLP_SORT_FASTCALL CVECTORMAP_SORT')+i('fable_string.h stlport/fable_containers.h CAnimationEntry')+'template void CVectorMap<unsigned long, CAnimationEntry>::Update();\n','CVectorMap<unsigned long, CAnimationEntry>::Update() -- sorts the map when it is dirty')
AC=d(VM+'CIVCOUNTEDPOINTER_ASSIGN')
AP='std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >'
AI=i('fable_string.h stlport/fable_containers.h CAnimComponentBase CIVCountedPointer CVectorMap')+'typedef %s TElem;\n'%AP
T('005e0d80',AC+AI+'template TElem* std::__copy<TElem*, TElem*, int>(TElem*, TElem*, TElem*, const std::random_access_iterator_tag&, int*);\n')
T('005e1310',d(VM+'STLP_DECAL_HEAP CANIMATIONENTRY_SIZE_BODIES CIVCOUNTEDPOINTER_ASSIGN CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE')+i('fable_string.h stlport/fable_containers.h CAnimationEntry')+'''typedef std::pair<unsigned long, CAnimationEntry> TElem;
template void std::__push_heap(TElem*, int, int, TElem, CKeyPairCompareLess<unsigned long, CAnimationEntry>);
''')
SW='namespace std { template <> void __fastcall swap<TElem>(TElem& a, TElem& b); }   // 0x005E0760\n'
T('005e19d0',AC+d('STLP_SORT_INTERNALS')+AI+SW+'template TElem* FABLE_STLP_FASTCALL std::__unguarded_partition(TElem*, TElem*, TElem, CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >);\n')
T('005e1e60',AC+AI+'template TElem* std::vector<TElem>::erase(TElem*);\n')
T('005e0760','#include <new>\n'+AC+d('STLP_VECTOR_SWAP')+AI+SW.split('   //')[0].replace('; }',' { TElem tmp = a; a = b; b = tmp; } }')+'\n','std::swap over the entries of the component map -- through a copy')
