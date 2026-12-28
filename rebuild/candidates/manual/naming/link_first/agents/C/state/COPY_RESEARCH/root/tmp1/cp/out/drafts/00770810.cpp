// Leaf: ?_M_insert_overflow@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@IAEXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@ABV32@ABU__false_type@2@I_N@Z
// STLport grows the vector of weapon-trail lists and copies its prefix, inserted value and suffix.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
namespace std {
// _List_base<Entry>::clear (0x004DA1A4) and ~list<Entry> (0x004DB5BB) are size bodies in Fable.exe; STLport's text (stlport/fable_containers.h).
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
template<> inline list<Entry>::~list()
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
struct __false_type;
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}
template void std::vector<Trail>::_M_insert_overflow(Trail*,const Trail&,const std::__false_type&,unsigned int,bool);
