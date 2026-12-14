#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SPEECH_CTOR_DECL26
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
typedef Tree Subject;
int main(){
    Order compare;
    EntryAllocator alloc;

    Storage<Subject> memory;
    for(int trial=0;trial<4096;++trial){
        unsigned char mark=static_cast<unsigned char>(1+trial%253);
        memset(memory.bytes,mark,sizeof(memory.bytes));
        Subject* subject=new(memory.bytes) Subject(compare,alloc);
        assert(subject->size()==0);

        std::_Rb_tree_node_base* node=0;
        memcpy(&node,subject,sizeof(node));
        assert(node && !node->_M_parent && !node->_M_color);
        assert(node->_M_left==node && node->_M_right==node);
        for(int i=0;i<4;++i)assert(memory.bytes[sizeof(Subject)+i]==mark);
        subject->~Subject();
    }
    puts("004dd19a_TEST PASS 4096 empty component menu trees");
    return 0;
}
