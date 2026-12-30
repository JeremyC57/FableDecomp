// Leaf: ?Update@CDrawDamage@NPlayerGui@@QAEXXZ
#pragma optimize("s", on)
// NPlayerGui::CDrawDamage::Update() -- age every queued damage value by one tick and drop the ones whose countdown went negative
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00644CE2, length 44 bytes.
// Callees: list<SDamageValue>::erase(iterator) @ 0x00655125 (the iterator by value, built in its argument slot `push ecx ; mov ecx,esp ; mov [ecx],eax`;
// the result iterator through a hidden pointer in the 4-byte local opened by the leading `push ecx`). PDB CDrawDamage: DamageValues (list, one sentinel
// pointer) at +0x2c, retail +0x28 (the CDrawBase vector is 4 bytes smaller in the shipped build). Shape: size TU; the two ways of advancing the node
// (`erase` result vs `next`) are tail-merged into one `mov eax,[eax]` because the erase result's first word is the node pointer; the sentinel is
// re-read from the member each iteration.
extern "C" void* __cdecl malloc(unsigned int size);

namespace std {
template <class T> class allocator;
template <class T> struct _Nonconst_traits;
struct _List_node_base { _List_node_base* _M_next; _List_node_base* _M_prev; };
template <class T> struct _List_node : public _List_node_base { T _M_data; };
template <class T, class Traits> struct _List_iterator {
    _List_node_base* _M_node;
    _List_iterator(_List_node_base* n) : _M_node(n) { }
    _List_iterator(const _List_iterator& o) : _M_node(o._M_node) { }
};
template <class T, class A = allocator<T> > class list {
public:
    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;
    _List_node<T>* _M_node;
    iterator erase(iterator position);                       // 0x00655125
};
}

namespace NPlayerGui {
class CDrawDamage {
public:
    class SDamageValue { public:
        long          Frames;                                // counted down by Update
        float         Value;
        unsigned char Flag;
    };
    unsigned char           _pad[0x28];
    std::list<SDamageValue> DamageValues;                    // +0x28
    void Update();
};
void CDrawDamage::Update()
{
    std::_List_node_base* n = DamageValues._M_node->_M_next;
    while (n != DamageValues._M_node) {
        if (--((std::_List_node<SDamageValue>*)n)->_M_data.Frames < 0)
            n = DamageValues.erase(std::list<SDamageValue>::iterator(n))._M_node;
        else
            n = n->_M_next;
    }
}
}
