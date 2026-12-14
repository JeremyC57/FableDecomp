#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#endif
#include "engine/EClothingSuitPart.h"
#include "stlport/fable_map.h"
typedef EClothingSuitPart Part;
typedef std::pair<const Part,long> Entry;
typedef std::map<Part,long> Parts;
typedef std::_Rb_tree_node<Entry> Node;
typedef std::_Rb_tree_node_base BaseNode;
typedef std::_Rb_tree<Part,Entry,std::_Select1st<Entry>,std::less<Part>,std::allocator<Entry> > Tree;

#ifndef FABLE_TEST_REAL_POINTERS
// Check the proposed lower-bound hint before inserting into a simple test tree.
template<> Tree::iterator Tree::insert_unique(Tree::iterator hint,const Entry& value){
    BaseNode* end=0;
    memcpy(&end,this,4);
    BaseNode* parent=end;
    BaseNode* candidate=end;
    BaseNode** at=&end->_M_parent;
    while(*at){
        parent=*at;
        Part part=static_cast<Node*>(parent)->_M_value_field.first;
        assert(part!=value.first);
        if(value.first<part){candidate=parent;at=&parent->_M_left;}
        else at=&parent->_M_right;
    }
    assert(hint._M_node==candidate && value.second==0);
    Node* node=static_cast<Node*>(malloc(sizeof(Node)));
    new(&node->_M_value_field) Entry(value);
    node->_M_parent=parent;
    node->_M_left=node->_M_right=0;
    node->_M_color=true;
    *at=node;
    if(parent==end || (parent==end->_M_left && candidate==parent))end->_M_left=node;
    if(parent==end || candidate==end)end->_M_right=node;
    unsigned count=size()+1;
    memcpy(reinterpret_cast<unsigned char*>(this)+4,&count,4);
    return iterator(node);
}
#endif

int main(){
    for(unsigned trial=0;trial<4096;++trial){
        Parts parts;
        long expected[6]={0};
        long* entries[6]={0};
        unsigned count=0;
        for(unsigned i=0;i<23;++i){
            unsigned slot=(i*(trial%7+1)+trial/7+i*i)%6;
            Part key=static_cast<Part>(slot);
            long& selection=parts[key];
            assert(selection==expected[slot]);
            if(entries[slot])assert(entries[slot]==&selection);
            else {++count;entries[slot]=&selection;}
            assert(parts.size()==count);
            selection=expected[slot]=long(i+trial*17)-103;
        }
        for(int j=0;j<6;++j)if(entries[j])assert(*entries[j]==expected[j]);
    }
    puts("005bbbf3_TEST PASS 4096 suit part maps, 94208 subscripts");
    return 0;
}
