// map::operator[](const unsigned __int64& k) -- STLport map<unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> subscript: find the key's slot, inserting a default-constructed movement when it is missing
// Leaf: ??A?$map@_KVCThingPosAndOrientation@CScriptedMapBrush@@U?$less@_K@std@@V?$allocator@U?$pair@$$CB_KVCThingPosAndOrientation@CScriptedMapBrush@@@std@@@4@@std@@QAEAAVCThingPosAndOrientation@CScriptedMapBrush@@AB_K@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082FB90, 192 bytes (+2 int3), thiscall `ret 4`, 0x50-byte frame.
// Identity: the brush's ThingsToMove map (callers 0x0082EA5B / 0x0082EA7B in SetThingToMove); the catalog label
//   "CThing_CalculateMovementTiming" is an autoname.
// Callees: _Rb_tree::_M_lower_bound(const key&) 0x0082F0D0 (STLport 4.6: the inline lower_bound wraps it, the node in
//   eax), __default_constructed((CThingPosAndOrientation*)0) 0x0082F5C0 (STLport's _STLP_DEFAULT_CONSTRUCTED: link-time
//   __fastcall, the null type pointer in ecx, the value through the hidden pointer), map::insert(iterator, const
//   value_type&) 0x0082F930 (the iterator through the hidden pointer). Its body has to be visible: VC7.1 then knows that the pair
//   temporary does not escape and schedules the default value's stores as retail does.
// Shape: STLport 4.x verbatim -- `iterator i = lower_bound(k); if (i == end() || key_comp()(k, (*i).first)) i =
//   insert(i, value_type(k, _STLP_DEFAULT_CONSTRUCTED(_Tp))); return (*i).second;` -- the u64 compare high dword first,
//   the 32-byte pair built in the frame (key, the C3DVector's memberwise copy, the angles), the hint iterator copied
//   into its argument slot, the result iterator on the dead `k` slot; `.second` is node + 0x18.
// Flags: /Gr
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
class C3DAngles {                                       // trivially copyable
public:
    float X, Y, Z;
};
class CScriptedMapBrush {
public:
    class CThingPosAndOrientation {                     // Ego_r.pdb, 24 bytes
    public:
        C3DVector Position;                             // +0x00
        C3DAngles FacingAngles;                         // +0x0c
    };
};

typedef std::pair<const unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation> CThingsToMoveEntry;
// Fidelity: scaffolding, not retail. Two member instances written out as inline full specializations, only so that this file's copies
//   equal the landed homes 0x004294E2 (_M_decrement, a size-optimised TU) and 0x0082F860 (insert_unique). The bodies are those of
//   stlport/fable_map.h with the types filled in. FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ is needed for the __default_constructed
//   call of operator[], but it gives both members a different text (64 and 168 bytes). Failed: `extern template` of the two (the row
//   needs both bodies visible, 192 bytes with another store order), the landed opt-in FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
//   (off under the define above), a header instance (one row).
namespace std {
#pragma optimize("s", on)
template<> inline _Rb_tree_node_base* __cdecl _Rb_global<bool>::_M_decrement(_Rb_tree_node_base* _M_node)
{
  if (_M_node->_M_color == false && _M_node->_M_parent->_M_parent == _M_node)
    _M_node = _M_node->_M_right;
  else if (_M_node->_M_left != 0) {
    _Base_ptr __y = _M_node->_M_left;
    while (__y->_M_right != 0)
      __y = __y->_M_right;
    _M_node = __y;
  }
  else {
    _Base_ptr __y = _M_node->_M_parent;
    while (_M_node == __y->_M_left) {
      _M_node = __y;
      __y = __y->_M_parent;
    }
    _M_node = __y;
  }
  return _M_node;
}
#pragma optimize("", on)
template<> inline pair<_Rb_tree_iterator<CThingsToMoveEntry,_Nonconst_traits<CThingsToMoveEntry> >,bool> _Rb_tree<unsigned __int64,CThingsToMoveEntry,_Select1st<CThingsToMoveEntry>,less<unsigned __int64>,allocator<CThingsToMoveEntry> >::insert_unique(const CThingsToMoveEntry& v) {
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    bool comp=true;
    while(x!=0) {
        y=x;
        comp=_M_key_compare(_Select1st<CThingsToMoveEntry>()(v),_S_key(x));
        x=comp?_S_left(x):_S_right(x);
    }
    iterator j=iterator(y);
    if(comp)
        if(j==begin()) return pair<iterator,bool>(_M_insert(y,y,v),true);
        else --j;
    if(_M_key_compare(_S_key(j._M_node),_Select1st<CThingsToMoveEntry>()(v)))
        return pair<iterator,bool>(_M_insert(x,y,v),true);
    return pair<iterator,bool>(j,false);
}
}

template CScriptedMapBrush::CThingPosAndOrientation&
std::map<unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation>::operator[](const unsigned __int64&);
