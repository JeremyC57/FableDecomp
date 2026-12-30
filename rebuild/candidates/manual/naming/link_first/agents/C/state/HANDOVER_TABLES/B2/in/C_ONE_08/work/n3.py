from hx import *
MO='''
template <class V, class K, class C>
void __fastcall GFSerialiseMapBinaryOut(CDataOutputStream& stream, const std::map<K, V, C>& value)
{
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    stream.WriteSLONG(value.size());
    for (typename std::map<K, V, C>::const_iterator it = value.begin(); it != value.end(); ++it) {
        keyTraits.TransferBinaryOut(stream, it->first);
        valueTraits.TransferBinaryOut(stream, it->second);
    }
}
'''
MS='CDATAOUTPUTSTREAM CPERSISTTRAITS STLP_TREE_MERASE_NOINLINE STLP_RB_INCREMENT_SIZE_OWNER_PASS27 SPEECH_GLOBAL_NOINLINE26 '
MI='CDataOutputStream stlport/fable_map.h CPersistTraits'
T('00632b30',d(MS+'CCHARSTRING PASS22_CPSCLIGHT_DATABASE_SERIALISE CMEMORYDATAINPUTSTREAM CDATAINPUTSTREAM')+i('fable_string.h '+MI)+MO+'''
template void __fastcall GFSerialiseMapBinaryOut<CCharString, unsigned long, std::less<unsigned long> >(CDataOutputStream& stream, const std::map<unsigned long, CCharString, std::less<unsigned long> >& value);
''')
T('006327e0',d(MS)+i(MI)+'''namespace NUISystem { enum ETableSprites; }
template <> struct CPersistTraits<NUISystem::ETableSprites> {
    void TransferBinaryOut(CDataOutputStream& stream, const NUISystem::ETableSprites& value) const { stream.WriteSLONG(value); }
};
'''+MO+'''
template void __fastcall GFSerialiseMapBinaryOut<long, NUISystem::ETableSprites, std::less<NUISystem::ETableSprites> >(CDataOutputStream& stream, const std::map<NUISystem::ETableSprites, long, std::less<NUISystem::ETableSprites> >& value);
''')
E('0062e900',(B('struct CStrikeEventList {','};\n'),''),('#include "engine/C3DVector.h"','''namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base {
public:
    SStrikeEventNode* Node;
    void clear();
    ~_List_base()
    {
        clear();
        if (Node)
            free(Node);
    }
};
}
template <class T> class CCountedPointer;

#include "engine/C3DVector.h"'''),('CStrikeEventList StrikeEvents;','class CStrikeEvent;\n    std::_List_base<CCountedPointer<CStrikeEvent>, std::allocator<CCountedPointer<CStrikeEvent> > > StrikeEvents;'))
LI='''namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class list {
public:
'''
E('00646b12',('extern const float DELTA_NOTIONAL_ZERO;','''namespace std {
template <class T> class allocator;
template <class T> struct _Nonconst_traits;
template <class T> struct _List_node {
    _List_node* _M_next;
    _List_node* _M_prev;
    T           _M_data;
};
template <class T, class Tr> struct _List_iterator {
    _List_node<T>* _M_node;
    _List_iterator() { }
    _List_iterator(const _List_iterator& o) : _M_node(o._M_node) { }
    T* operator->() const { return &_M_node->_M_data; }
    bool operator!=(const _List_iterator& o) const { return _M_node != o._M_node; }
    _List_iterator& operator++() { _M_node = _M_node->_M_next; return *this; }
};
template <class T, class A = allocator<T> > class list {
public:
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
    _List_node<T>* _M_node;
    iterator begin() { iterator it; it._M_node = _M_node->_M_next; return it; }
    iterator end() { iterator it; it._M_node = _M_node; return it; }
    iterator erase(iterator position);                         // 0x00655A52
};
}
extern const float DELTA_NOTIONAL_ZERO;'''),(B('    struct SNode {','    void*          __vftable;'),'    void*          __vftable;'),('    CChangeTextList ChangeTexts;','    std::list<CChangeText> ChangeTexts;'),('    iterator it = ChangeTexts','    std::list<CChangeText>::iterator it = ChangeTexts'))
E('00647457',(B('    struct CUpdateNode {','    void*           __vftable;'),'    void*           __vftable;'),('namespace NPlayerGui {\ntemplate <class T> struct CVector',LI+'''    struct node {
        node* _M_next;
        node* _M_prev;
        T     _M_data;
    };
    node* _M_node;
    void push_back(const T& value);                            // 0x00655F36
};
}
namespace NPlayerGui {
template <class T> struct CVector'''),('    CUpdateList     Updates;','    std::list<CStatUpdate> Updates;'),('for (CUpdateNode* it','for (std::list<CStatUpdate>::node* it'))
E('00647511',('namespace NPlayerGui {\nstruct CStatBarInfo',LI+'''    struct node {
        node* next;
        node* prev;
        T     value;
    };
    node* Node;
    void push_back(const T& value);                            // 0x00655F62
};
}
namespace NPlayerGui {
struct CStatBarInfo'''),(B('struct CAutoPickup {','class CAutoPickupBar { public:'),'''class CAutoPickupBar { public:
    class CAutoPickup { public:
        long DefIndex;
        long Count;
        float TimeRemaining;
    };'''),('    CRetailList_AutoPickup Pickups;','    std::list<CAutoPickup> Pickups;'),('CRetailList_AutoPickup::SNode* node;','std::list<CAutoPickup>::node* node;'))
E('0064e0da',(B('struct SGuildSealMessage {','struct CMessageDeque {'),'struct CMessageDeque {'),(B('struct CMessageDeque {','};\n'),''),('    CMessageDeque Messages;','    std::deque<std::pair<CCharString, long> > Messages;'),('SGuildSealMessage(text, time)','std::pair<CCharString, long>(text, time)'),
 ('using NInventory::CTCInventoryBase;','#define FABLE_RETAIL_STLP_DEQUE_PUSH_BACK_OUTOFLINE\n#define FABLE_RETAIL_STLP_STACK_EMPTY\n#include "stlport/fable_deque.h"\n// STLport\'s pair constructor, expanded: retail builds the pair in place in this size unit.\nnamespace std { template <> FABLE_FORCEINLINE pair<CCharString, long>::pair(const CCharString& a, const long& b) : first(a), second(b) { } }\nusing NInventory::CTCInventoryBase;'),('#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n','#define FABLE_RETAIL_STLP_BITSET_TEST_DECL\n'))
