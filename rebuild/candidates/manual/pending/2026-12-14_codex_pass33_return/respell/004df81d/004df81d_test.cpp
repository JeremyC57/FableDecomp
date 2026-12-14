#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#include "stlport/fable_map.h"

namespace NUISystem { class CComponent; }
typedef NUISystem::CComponent* ItemKey;
typedef std::pair<ItemKey const,long> Entry;
typedef std::allocator<Entry> EntryAllocator;
typedef std::less<ItemKey> Order;
typedef std::_Rb_tree<ItemKey,Entry,std::_Select1st<Entry>,Order,EntryAllocator> Tree;

typedef std::map<ItemKey,long> Menu;
template<class T> union Storage {
    double align;
    unsigned char bytes[sizeof(T)+4];
};
typedef Menu Subject;
int main(){

    Storage<Subject> memory;
    for(int trial=0;trial<4096;++trial){
        unsigned char mark=static_cast<unsigned char>(1+trial%253);
        memset(memory.bytes,mark,sizeof(memory.bytes));
        Subject* subject=new(memory.bytes) Subject();
        assert(subject->size()==0);

        std::_Rb_tree_node_base* node=0;
        memcpy(&node,subject,sizeof(node));
        assert(node && !node->_M_parent && !node->_M_color);
        assert(node->_M_left==node && node->_M_right==node);
        for(int i=0;i<4;++i)assert(memory.bytes[sizeof(Subject)+i]==mark);
        // Exercise the generated non-empty tree destructor on one- and three-node trees.
        typedef std::_Rb_tree_node<Entry> Node;
        assert(sizeof(Node)==24);
        unsigned count=trial%3==0?0:(trial%3==1?1:3);
        if(count){
            Node* nodes[3];
            for(unsigned i=0;i<count;++i){
                nodes[i]=new(malloc(sizeof(Node))) Node();
                nodes[i]->_M_parent=i?nodes[0]:node;
                nodes[i]->_M_left=nodes[i]->_M_right=0;
                nodes[i]->_M_color=i==0;
            }
            node->_M_parent=node->_M_left=node->_M_right=nodes[0];
            if(count==3){
                node->_M_left=nodes[0]->_M_left=nodes[1];
                node->_M_right=nodes[0]->_M_right=nodes[2];
            }
            memcpy(memory.bytes+4,&count,4);
            assert(subject->size()==count);
        }
        subject->~Subject();
    }
    puts("004df81d_TEST PASS 4096 component map lifetimes");
    return 0;
}
