// std::map<EIdleStateGroup, long>::operator[](EIdleStateGroup const& __k) -- the value for k, inserting a zero value when missing
// Leaf: ??A?$map@W4EIdleStateGroup@@JU?$less@W4EIdleStateGroup@@@std@@V?$allocator@U?$pair@$$CBW4EIdleStateGroup@@J@std@@@3@@std@@QAEAAJABW4EIdleStateGroup@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00802190, 115 bytes, thiscall, `ret 4`.
// Identity (proven): every caller (CTCIdleScheduler::RegisterIdleStateGroup 0x00801920, ChooseNewIdle 0x00801A50) applies it to this+0x18 and stores / compares a long weight: Ego_r.pdb CTCIdleScheduler holds IdleStates (map<EIdleStateGroup, CAIStateGroupBase*>, PDB +0x0C) then IdleStatesWeight (map<EIdleStateGroup, long>, PDB +0x1C; retail +0x18 with 12-byte STLport maps); its insert is 0x00801EC0 (landed as SignedKeyTree::_Rb_tree::insert_unique).
// Callees: _Rb_tree<...>::insert_unique(iterator, const value_type&) 0x00801EC0 (the iterator by value, the result through a hidden pointer).
// Shape (family M160, representative 0x005E9760): STLport 4.6 `iterator __i = lower_bound(__k); if (__i == end() ||
//   key_comp()(__k, (*__i).first)) __i = insert(__i, value_type(__k, _Tp())); return (*__i).second;` -- the M130 model with a
//   plain 4-byte value (the pair temporary in the 8-byte frame, the result homed in the dead k slot). The text is that of the shared
//   stlport/fable_map.h with the switches of the callee's row 0x00801EC0. Speed TU.
// Inline-budget: FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 (__forceinline _Construct) -- retail's _M_create_node 0x004E6210 constructs the pair in place
//   (0x004E6218..0x004E622E); without it the copy here calls _Construct.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27   // 0x004E6210 constructs the pair in place
#include "fable_compiler.h"
#include "stlport/fable_map.h"
enum EIdleStateGroup;
// The map's insert members come from a unit compiled for size: 0x004E6210 _M_create_node, 0x004E6466 _M_insert, 0x004E63E0 insert_unique (the last two with
// a frame pointer). The hinted insert_unique calls them, and its whole chain has to be in sight here: declared only, the pair's stores stand in another order.
// So this unit holds the STLport 4.6 bodies of these members in that mode.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
typedef pair<const EIdleStateGroup, long> CIdleGroupEntry;
typedef _Rb_tree<EIdleStateGroup, CIdleGroupEntry, _Select1st<CIdleGroupEntry>, less<EIdleStateGroup>, allocator<CIdleGroupEntry> > CIdleGroupTree;
template<>
inline CIdleGroupTree::_Link_type CIdleGroupTree::_M_create_node(const CIdleGroupEntry& x) {
    _Link_type p=this->_M_header.allocate(1);
    _Construct(&p->_M_value_field,x);
    return p;
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<>
inline CIdleGroupTree::iterator CIdleGroupTree::_M_insert(_Rb_tree_node_base* raw_x,_Rb_tree_node_base* raw_y,const CIdleGroupEntry& value,_Rb_tree_node_base* raw_w) {
    _Link_type w=(_Link_type)raw_w;
    _Link_type x=(_Link_type)raw_x;
    _Link_type y=(_Link_type)raw_y;
    _Link_type z;
    if(y==this->_M_header._M_data || (w==0 && (x!=0 || _M_key_compare(_Select1st<CIdleGroupEntry>()(value),_S_key(y))))) {
        z=_M_create_node(value);
        _S_left(y)=z;
        if(y==this->_M_header._M_data) {_M_root()=z;_M_rightmost()=z;}
        else if(y==_M_leftmost()) _M_leftmost()=z;
    } else {
        z=_M_create_node(value);
        _S_right(y)=z;
        if(y==_M_rightmost()) _M_rightmost()=z;
    }
    _S_parent(z)=y;
    _S_left(z)=0;
    _S_right(z)=0;
    _Rb_global_inst::_Rebalance(z,this->_M_header._M_data->_M_parent);
    ++_M_node_count;
    return iterator(z);
}
template<>
inline pair<CIdleGroupTree::iterator,bool> CIdleGroupTree::insert_unique(const CIdleGroupEntry& v) {
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    bool comp=true;
    while(x!=0) {
        y=x;
        comp=_M_key_compare(_Select1st<CIdleGroupEntry>()(v),_S_key(x));
        x=comp?_S_left(x):_S_right(x);
    }
    iterator j=iterator(y);
    if(comp)
        if(j==begin()) return pair<iterator,bool>(_M_insert(y,y,v),true);
        else j._M_node=_Rb_global_inst::_M_decrement(j._M_node);
    if(_M_key_compare(_S_key(j._M_node),_Select1st<CIdleGroupEntry>()(v)))
        return pair<iterator,bool>(_M_insert(x,y,v),true);
    return pair<iterator,bool>(j,false);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
template long& std::map<EIdleStateGroup, long>::operator[](const EIdleStateGroup&);
