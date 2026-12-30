from hx import *
# shared containers instead of local models of std::pair / list / vector / _Rb_tree (local_models.py)
def Y(a,*subs):
    if a in LEFT: return
    t=text('w/pre9/'+src(a)).replace('\r\n','\n')
    for o,n in subs:
        if hasattr(o,'sub'): t,k=o.subn(lambda m:n,t,count=1); assert k,(a,o.pattern[:80])
        else: assert o in t,(a,o[:80]); t=t.replace(o,n)
    put(a,t)
R=lambda x:re.compile(x,re.S)
NS=R(r'namespace std \{\n.*?\n\}\n')                                                       # the first local namespace std block
def L(*sw): return d('STLP_LIST',*sw)+i('stlport/fable_containers.h')
PR=R(r'#pragma optimize\("y", off\)\n#pragma optimize\("s", on\)\n|#pragma optimize\("s", on\)\n#pragma optimize\("y", off\)\n')
def Q(*sw): return (PR,L(*sw)+NF+SZ)                                                         # the containers in speed mode as their homes (0x0041C7A0), the row's own function in size mode
Y('00647511',(NS,''),Q('STLP_LIST_PUSHBACK_DECL_PASS26'),('std::list<CAutoPickup>::node* node;','std::list<CAutoPickup>::iterator it;'),
 ('for (node = Pickups.Node->next; node != Pickups.Node; node = node->next) {','for (it = Pickups.begin(); it != Pickups.end(); ++it) {'),('node->value.','it->'),(R(r'            it->TimeRemaining = m_pInfo->PickupDisplayTime;[^\n]*\n            \+\+it->Count;[^\n]*\n'),'            CAutoPickup* pickup = &*it;\n            pickup->TimeRemaining = m_pInfo->PickupDisplayTime;\n            ++pickup->Count;\n'))
Y('00647457',(NS,''),Q('STLP_LIST_PUSHBACK_DECL_PASS26'),('for (std::list<CStatUpdate>::node* it = Updates._M_node->_M_next; it != Updates._M_node; it = it->_M_next) {','for (std::list<CStatUpdate>::iterator it = Updates.begin(); it != Updates.end(); ++it) {'),('it->_M_data.','it->'))
Y('00646b12',(NS,''),Q('STLP_LIST_ERASE_DECL'))
Y('0064b6da',(R(r'namespace std \{ template[^\n]*\n'),L('STLP_LIST_PUSHBACK_DECL_PASS26')))
Y('006590a0',(R(r'class CVillageTaskSecuritySweep;.*?typedef CCountedPointer<CVillageTaskSecuritySweep> CTaskPointer;\n'),'typedef CCountedPointer<CVillageTaskSecuritySweep> CTaskPointer;\n'),(R(r'#pragma optimize\("s", ?on\)\n'),d('CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY')+L('STLP_LIST_CLEAR_OUTOFLINE')+i('CCountedPointer CVillageTaskSecuritySweep')+SZ),
 (R(r'struct Task \{[^\n]*\n'),''),(R(r'struct ListNode \{.*?\n\};[^\n]*\n'),''),(R(r'struct List .*?\n\};[^\n]*\n'),''),(R(r'    List list;'),'    std::list<CTaskPointer> list;'),
 (R(r'    List\* lst = &list;[^\n]*\n.*?lst->clear\(\);[^\n]*\n'),'''    std::list<CTaskPointer>::iterator end = list.end();
    for (std::list<CTaskPointer>::iterator it = list.begin(); it != end; ++it)
        (*it)->HasBecomeInvalid = true;
    list.clear();                             // jmp 0x65fefc (tail call)
'''))
Y('0062e900',(R(r'namespace std \{\n.*?\n\}\ntemplate <class T> class CCountedPointer;\n'),L('STLP_LIST_CLEAR_OUTOFLINE')+i('CCountedPointer')),(R(r'    class CStrikeEvent;\n    std::_List_base<[^\n]*StrikeEvents;'),'    class CStrikeEvent;\n    std::list<CCountedPointer<CStrikeEvent> > StrikeEvents;'),(R(r'struct SStrikeEventNode;[^\n]*\n'),''))
Y('005dedc0',(R(r'namespace std \{ template <class K, class V> struct pair [^\n]*\n'),d('STLP_SORT_FASTCALL')+i('stlport/fable_containers.h')),(R(r'namespace std \{ template <class I, class C> void __fastcall sort[^\n]*\n'),''))
Y('0066dc50',(R(r'namespace std \{\n.*?\n\}\n'),d('STLP_VECTOR STLP_VECTOR_RESIZE_ONE_DECL STLP_VECTOR_SWAP')+i('stlport/fable_containers.h')),('RegionMinimapCellList.Free();','std::vector<RegionMinimapCellData>().swap(RegionMinimapCellList);'))
VA=d('STLP_VECTOR STLP_VECTOR_ASSIGN STLP_VECTOR_COPY_DECL_ONLY')+i('stlport/fable_containers.h')
Y('00675b60',(NS,VA))
for a in('0086d980','0086d9d0'): Y(a,(R(r'namespace std \{ template <class T> class allocator; \}\nnamespace std \{\n.*?\n\}\nnamespace std \{\n.*?\n\}\n'),d('STLP_FILL_FASTCALL')+i('rebuild_abi.h')+VA),(R(r'namespace std \{\ntemplate <class _ForwardIter, class _Tp>.*?\n\}\n\}\n|namespace std \{\n(//[^\n]*\n)*template <class _ForwardIter.*?\n\}[^\n]*\n\}[^\n]*\n'),''))
Y('006be080',(R(r'namespace std \{\n.*?\n\}\n'),d('STLP_VECTOR STLP_VECTOR_PUSHBACK_OUTOFLINE STLP_SORT_FASTCALL')+i('stlport/fable_containers.h')),('std::sort(Entries.Start, Entries.Finish, Compare);','std::sort(Entries.begin(), Entries.end(), Compare);'))
Y('006e61a0',(NS,d('STLP_VECTOR STLP_VECTOR_COPY_DECL_ONLY STLP_VECTOR_DTOR_OUTOFLINE STLP_VECTOR_BASE_DTOR_DECL_ONLY STLP_MAP STLP_TREE_INSERT_UNIQUE_DECL_ONLY')+i('stlport/fable_map.h')),(R(r'namespace std \{[^\n]*\n(//[^\n]*\n)*template<class T1, class T2> struct pair.*?\n\};?\n.*?\n\}[^\n;]*\n'),''),(R(r'namespace std \{[^\n]*\n(//[^\n]*\n)*template<class T> struct less.*?\n\};\n\}[^\n]*\n'),''))
Y('007152f0',(NS,L('STLP_LIST_ERASE_DECL')))
FE=d('STLP_DEQUE_DTOR_DECL_ONLY STLP_DEQUE_COPY_CTOR STLP_STACK_TOP_POP STLP_STACK_EMPTY')+i('stlport/fable_deque.h')
Y('005959ab',(R(r'namespace std \{\n.*?\n#pragma auto_inline\(on\)\n'),d('STLP_DEQUE_DTOR_DECL_ONLY STLP_DEQUE_DTOR_EXPANDED_ONE STLP_DEQUE_COPY_CTOR_DECL_ONLY_ONE STLP_DEQUE_BACK_POP_BODIES STLP_DEQUE_MDECREMENT_BODY_ONE STLP_STACK_TOP_POP STLP_STACK_EMPTY')+i('stlport/fable_deque.h')),
 (R(r'template <class T, class C = deque<T> > class stack \{.*?\n\};\n\}\n'),''))
Y('0059525d',(R(r'namespace std \{\n.*?\n\}\n\n*namespace NUISystem'),FE+d('STLP_VECTOR STLP_MAP STLP_TREE_CLEAR_OUTOFLINE STLP_RB_INCREMENT_SIZE_OWNER_PASS27')+i('stlport/fable_map.h')+SZ+'\nnamespace NUISystem'))
Y('00698840',(R(r'namespace std \{\n.*?\n\}\n'),d('STLP_MAP STLP_TREE_FIND_MEMBER_TEMPLATE_DECL')+i('stlport/fable_map.h')))
T('00655bc4',SZ+d('STLP_LIST STLP_LIST_CREATE_NODE_NOINLINE')+'#include <new>\n#include "stlport/fable_containers.h"\n#pragma optimize("", on)\n'+d('DEF_CLASS_BASE CENGINEPERSISTENTPRIMITIVEBASE CPLAYERGUI CPLAYERGUI_GUIMODE NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23')+i('fable_string.h CRGBColour NPlayerGui_CAutoPickupBar')+SZ+"""
template std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::iterator std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::insert(std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::iterator, const NPlayerGui::CAutoPickupBar::CAutoPickup&);
""")
Y('005bf414',(R(r'enum ETCInterfaceType \{ \};[^\n]*\n'),i('ETCInterfaceType')),(R(r'\nnamespace NInventory \{\nclass CTCInventoryBase \{.*?\n\};\n\}\n'),'\n'+d('CTCBASE CTCINVENTORYBASE CTCINVENTORYBASE_CONFISCATED CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22')+i('NInventory_CTCInventoryBase')),
 ('std::find_if(CategoriesFirst, CategoriesLast, ','// begin and end of Categories, read in place: with the begin() / end() calls the compiler keeps `this` in another register\n    std::find_if(reinterpret_cast<NInventory::CCategory**>(&Categories)[0], reinterpret_cast<NInventory::CCategory**>(&Categories)[1], '))
