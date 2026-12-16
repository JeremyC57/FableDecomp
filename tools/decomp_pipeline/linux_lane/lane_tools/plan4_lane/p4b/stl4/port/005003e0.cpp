#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#include <new>
#include "stlport/fable_map.h"
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E

class CThingAICreature;

struct CRefCounted {                                // reference count at +4 of a def
    long Count;
    void DecRef() { --Count; }
    long GetRefCount() const { return Count; }
};

class CSimBuildingDef {                             // Ego_r.pdb names, retail offsets
public:
    virtual void v00();
    virtual void Destroy() const;                   // slot 1 (+0x04)
    mutable CRefCounted Ref;                        // +0x04
    unsigned char _pad08[0x3c - 0x08];              // CParentDefClassBase remainder
    long Property;                                  // +0x3C ESimBuildingProperty
    long WorkSpaces;                                // +0x40
    long LiveSpaces;                                // +0x44
    FABLE_FORCEINLINE void ReleaseTemporary() const { Ref.DecRef(); if (Ref.GetRefCount() == 0) Destroy(); }
};

template <class T> class CDefPointer {
public:
    T* Object;
    FABLE_FORCEINLINE ~CDefPointer() { if (Object) Object->ReleaseTemporary(); }
    T* operator->() const { return Object; }
};

class CThingBuilding {
public:
    CDefPointer<const CSimBuildingDef> PeekPSimDefinition() const;   // 0x0082D2D0
};



// Same-TU bodies of the two map members (the template instances this TU emits; graded only through their effect:
// VC7.1 sees that neither lets the key or the iterator escape).
#pragma auto_inline(off)
template <class K, class T, class Compare, class A>
typename std::map<K, T, Compare, A>::iterator std::map<K, T, Compare, A>::find(const K& k)
{
    std::_Rb_tree_node_base* y = _M_header._M_data;
    std::_Rb_tree_node_base* x = _M_header._M_data->_M_parent;
    while (x != 0) {
        if (!(static_cast<_Node*>(x)->_M_value_field.first < k)) { y = x; x = x->_M_left; }
        else x = x->_M_right;
    }
    if (y == _M_header._M_data || k < static_cast<_Node*>(y)->_M_value_field.first)
        return end();
    return iterator(y);
}

template <class K, class T, class Compare, class A>
void std::map<K, T, Compare, A>::erase(iterator position)
{
    _Node* y = (_Node*)std::_Rb_global<bool>::_Rebalance_for_erase(position._M_node, _M_header._M_data->_M_parent,
        _M_header._M_data->_M_left, _M_header._M_data->_M_right);
    std::_Destroy(&y->_M_value_field);
    if (y != 0) free(y);
    --_M_node_count;
}
#pragma auto_inline(on)

void __fastcall AddToWorkBuildingList(CThingAICreature* creature,
    std::map<CThingBuilding*, std::list<CThingAICreature*> >& buildings, CThingBuilding* building)
{
    std::map<CThingBuilding*, std::list<CThingAICreature*> >::iterator it = buildings.find(building);
    CDefPointer<const CSimBuildingDef> def = it->first->PeekPSimDefinition();
    if (def.Object) {
        if (it->second.size() + 1 < (unsigned int)def->WorkSpaces)
            it->second.push_back(creature);
        else
            buildings.erase(it);
    }
}