// Leaf: ?erase@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@PAV32@0@Z
// Erase a range of weapon-trail lists and destroy the trailing elements.
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
namespace std {
// ~_List_base<Entry> (0x004DB5BB) and _List_base<Entry>::clear (0x004DA1A4) are size bodies in Fable.exe and this unit is /O2 code; STLport's text
// (stlport/fable_containers.h). The __destroy_aux copy 0x00770350 expands both; ~list is STLport's empty destructor.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline void _List_base<Entry, allocator<Entry> >::clear()
{
    _List_node<Entry>* cur = (_List_node<Entry>*)_M_node._M_data->_M_next;
    while (cur != _M_node._M_data) {
        _List_node<Entry>* tmp = cur;
        cur = (_List_node<Entry>*)cur->_M_next;
        _Destroy(&tmp->_M_data);
        _M_node.deallocate(tmp, 1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
template<> inline _List_base<Entry, allocator<Entry> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
template<> inline list<Entry>::~list() { }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
template Trail* std::vector<Trail>::erase(Trail*, Trail*);
