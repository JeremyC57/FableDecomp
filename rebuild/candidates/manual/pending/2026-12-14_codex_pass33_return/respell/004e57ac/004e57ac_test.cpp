#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_MAP
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#endif
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"

typedef EClothingSuitPart Part;
typedef std::pair<Part const,long> Entry;
typedef std::map<Part,long> Parts;
typedef std::_Rb_tree_node<Entry> Node;
typedef std::_Rb_tree_node_base Base;
typedef std::_Rb_tree<Part,Entry,std::_Select1st<Entry>,std::less<Part>,std::allocator<Entry> > Tree;

#ifndef FABLE_TEST_REAL_POINTERS
template<> void __cdecl std::_Rb_global<bool>::_Rebalance(Base* node, Base*& root){
    assert(root && node && node->_M_parent && !node->_M_left && !node->_M_right);
    node->_M_color=true;
}
#endif
// Find the leaf and call the production private member from a test specialization.
template<> Tree::iterator Tree::insert_unique(Tree::iterator hint,const Entry& value){
    Base* head=hint._M_node;
    Base* parent=head;
    Base* cur=head->_M_parent;
    while(cur){
        parent=cur;
        Part key=static_cast<Node*>(cur)->_M_value_field.first;
        assert(key!=value.first);
        cur=value.first<key ? cur->_M_left : cur->_M_right;
    }
    bool left=parent==head || value.first<static_cast<Node*>(parent)->_M_value_field.first;
    bool force=(value.second&1)!=0;
    return _M_insert(force && left ? parent : 0, parent, value, force && !left ? parent : 0);
}
static int inspect(Base* parent,Base* node,int lo,int hi){
    if(!node)return 0;
    assert(node->_M_parent==parent);
    int key=static_cast<Node*>(node)->_M_value_field.first;
    assert(lo<key && key<hi);
    return 1+inspect(node,node->_M_left,lo,key)+inspect(node,node->_M_right,key,hi);
}
int main(){
    for(unsigned trial=0;trial<4096;++trial){
        Parts parts;
        int lo=6,hi=-1;
        unsigned perm=trial%720;
        int order[6]={0,1,2,3,4,5};
        for(int i=0;i<6;++i){
            unsigned k=perm%(6-i)+i;
            perm/=6-i;
            int slot=order[k];
            order[k]=order[i];
            Part key=static_cast<Part>(slot);
            long value=long(trial)+i;
            Parts::iterator result=parts.insert(parts.end(), Entry(key,value));
            assert((*result).first==key && (*result).second==value);
            assert(parts.size()==i+1);
            if(slot<lo)lo=slot;
            if(slot>hi)hi=slot;
            Base* head=parts.end()._M_node;
            assert(inspect(head,head->_M_parent,-1,6)==i+1);
            assert(static_cast<Node*>(head->_M_left)->_M_value_field.first==lo);
            assert(static_cast<Node*>(head->_M_right)->_M_value_field.first==hi);
        }
    }
    puts("004e57ac_TEST PASS 4096 suit part insertion orders");
    return 0;
}
