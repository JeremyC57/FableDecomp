#ifndef FABLE_STLPORT_FABLE_UI_SIZE_COPIES_H
#define FABLE_STLPORT_FABLE_UI_SIZE_COPIES_H
// Size-built bodies of the templates that the UI's units share: map<unsigned long, NUISystem::CUIState>, map<CCharString, long> and
// CCountedPointer<NUISystem::CComponent>. Fidelity: scaffolding, not retail: it is for link determinism. A unit built for speed emits its
// own speed copies of them, while Fable.exe kept the copies of a unit built for size (0x00428000 to 0x0042E000), whose rows set the same
// pragmas. VC7.1 gives a template instance the setting at the end of the file and an explicit specialization the one at its definition, so
// each body stands here once more, token for token the shared header's (stlport/fable_map.h, stlport/fable_containers.h,
// engine/CCountedPointer.h). All stay visible and inline, so that the callers expand them as before.
// Include after the headers above and before the first use of the instances; needs FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28, which
// supplies the pair's constructor 0x0042AA96, the tree's lower bound 0x0042AD6C and the map's index 0x0042D5B1. Each block ends with
// optimize("", on): no row-head optimize pragma may stand before this include.
#if !defined(FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28)
#error stlport/fable_ui_size_copies.h needs FABLE_RETAIL_STLP_CUISTATE_MAP_OWNERS_PASS28
#endif
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/NUISystem_CUIState.h"
#ifdef _MSC_VER
namespace std {
typedef pair<const CCharString, long> CStringLongPair;
typedef _Rb_tree<CCharString, CStringLongPair, _Select1st<CStringLongPair>, less<CCharString>, allocator<CStringLongPair> > CStringLongTree;
#pragma optimize("y", off)
#pragma optimize("s", on)
// 0x0042B467, 87 bytes. Out of line in every caller. The row's text: the header node is read once.
template<> template<> __declspec(noinline) inline _Rb_tree_node<CStringLongPair>* CStringLongTree::_M_find<CCharString>(const CCharString& key) const
{
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    _Link_type header=this->_M_header._M_data;
    while(x!=0) {
        if(!_M_key_compare(_S_key(x),key)) {y=x;x=_S_left(x);}
        else x=_S_right(x);
    }
    if(y==header || _M_key_compare(key,_S_key(y)))y=header;
    return y;
}
#pragma optimize("", on)
#pragma optimize("s", on)
template<> inline map<CCharString, long>::const_iterator map<CCharString, long>::find(const CCharString& key) const {return _M_t.find(key);} // 0x0042BEF2
template<> inline void _Construct(CUIStatePair* p,const CUIStatePair& v) { new(p) CUIStatePair(v); }
template<> inline _Rb_tree_iterator<CUIStatePair,_Nonconst_traits<CUIStatePair> >& _Rb_tree_iterator<CUIStatePair,_Nonconst_traits<CUIStatePair> >::operator++(){this->_M_node=_Rb_global_inst::_M_increment(this->_M_node);return *this;} // 0x00429CFB
template<> inline _Rb_tree_iterator<CUIStatePair,_Nonconst_traits<CUIStatePair> >& _Rb_tree_iterator<CUIStatePair,_Nonconst_traits<CUIStatePair> >::operator--(){this->_M_node=_Rb_global_inst::_M_decrement(this->_M_node);return *this;}
template<> inline CUIStateTree::_Link_type CUIStateTree::_M_create_node(const CUIStatePair& x){_Link_type p=this->_M_header.allocate(1);std::_Construct(&p->_M_value_field,x);return p;} // 0x0042BDF0
#pragma optimize("y", off)
// 0x0042CB08
template<> inline CUIStateTree::iterator CUIStateTree::_M_insert(_Rb_tree_node_base* raw_x,_Rb_tree_node_base* raw_y,const CUIStatePair& value,_Rb_tree_node_base* raw_w){
    _Link_type w=(_Link_type)raw_w;
    _Link_type x=(_Link_type)raw_x;
    _Link_type y=(_Link_type)raw_y;
    _Link_type z;
    if(y==this->_M_header._M_data || (w==0 && (x!=0 || _M_key_compare(_Select1st<CUIStatePair>()(value),_S_key(y))))) {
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
// 0x0042CEE3
template<> inline pair<CUIStateTree::iterator,bool> CUIStateTree::insert_unique(const CUIStatePair& v){
    _Link_type y=this->_M_header._M_data;
    _Link_type x=_M_root();
    bool comp=true;
    while(x!=0) {
        y=x;
        comp=_M_key_compare(_Select1st<CUIStatePair>()(v),_S_key(x));
        x=comp?_S_left(x):_S_right(x);
    }
    iterator j=iterator(y);
    if(comp)
        if(j==begin()) return pair<CUIStateTree::iterator,bool>(_M_insert(y,y,v),true);
        else --j;
    if(_M_key_compare(_S_key(j._M_node),_Select1st<CUIStatePair>()(v)))
        return pair<CUIStateTree::iterator,bool>(_M_insert(x,y,v),true);
    return pair<CUIStateTree::iterator,bool>(j,false);
}
// 0x0042D2C6
template<> inline CUIStateTree::iterator CUIStateTree::insert_unique(iterator position,const CUIStatePair& v){
    if(position._M_node==this->_M_header._M_data->_M_left) {
        if(size()<=0)
            return insert_unique(v).first;
        if(_M_key_compare(_Select1st<CUIStatePair>()(v),_S_key(position._M_node)))
            return _M_insert(position._M_node,position._M_node,v);
        else {
            bool comp_pos_v=_M_key_compare(_S_key(position._M_node),_Select1st<CUIStatePair>()(v));
            if(comp_pos_v==false)
                return position;
            iterator after=position;
            ++after;
            if(after._M_node==this->_M_header._M_data)
                return _M_insert(0,position._M_node,v,position._M_node);
            if(_M_key_compare(_Select1st<CUIStatePair>()(v),_S_key(after._M_node))) {
                if(_S_right(position._M_node)==0)
                    return _M_insert(0,position._M_node,v,position._M_node);
                else
                    return _M_insert(after._M_node,after._M_node,v);
            }
            else
                return insert_unique(v).first;
        }
    }
    else if(position._M_node==this->_M_header._M_data) {
        if(_M_key_compare(_S_key(_M_rightmost()),_Select1st<CUIStatePair>()(v)))
            return _M_insert(0,_M_rightmost(),v,position._M_node);
        else
            return insert_unique(v).first;
    }
    else {
        iterator before=position;
        --before;
        bool comp_v_pos=_M_key_compare(_Select1st<CUIStatePair>()(v),_S_key(position._M_node));
        if(comp_v_pos && _M_key_compare(_S_key(before._M_node),_Select1st<CUIStatePair>()(v))) {
            if(_S_right(before._M_node)==0)
                return _M_insert(0,before._M_node,v,before._M_node);
            else
                return _M_insert(position._M_node,position._M_node,v);
        }
        else {
            iterator after=position;
            ++after;
            bool comp_pos_v=!comp_v_pos;
            if(!comp_v_pos)
                comp_pos_v=_M_key_compare(_S_key(position._M_node),_Select1st<CUIStatePair>()(v));
            if((!comp_v_pos) && comp_pos_v &&
               (after._M_node==this->_M_header._M_data || _M_key_compare(_Select1st<CUIStatePair>()(v),_S_key(after._M_node)))) {
                if(_S_right(position._M_node)==0)
                    return _M_insert(0,position._M_node,v,position._M_node);
                else
                    return _M_insert(after._M_node,after._M_node,v);
            }
            else {
                if(comp_v_pos==comp_pos_v)
                    return position;
                else
                    return insert_unique(v).first;
            }
        }
    }
}
#pragma optimize("", on)
}
#pragma optimize("s", on)
template<> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData() // 0x004291DE
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); } // 0x00429C53
template<> inline void CCountedPointer<NUISystem::CComponent>::Reset(NUISystem::CComponent* p) // 0x00429C6F
{
    ReleaseData();
    Data = p;
    if (p)
        Info = new CCPPointerInfo(1, DeleteData, (void*)Data);
}
#pragma optimize("", on)
#endif
#endif
