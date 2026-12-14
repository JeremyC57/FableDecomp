#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "engine/CEnginePrimitiveHandle.h"
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#include "stlport/fable_map.h"

typedef CEnginePrimitiveHandle Handle;
typedef std::vector<Handle> Handles;
inline CBaseClass::CBaseClass(){}
inline CBaseClass::~CBaseClass(){}
static unsigned word(const void* p,int i){
    unsigned result;
    memcpy(&result,static_cast<const unsigned char*>(p)+4*i,4);
    return result;
}

typedef long Key;
typedef CEnginePrimitiveHandle Value;
typedef std::pair<Key const,Value> Entry;
typedef std::map<Key,Value> Subject;
template<class T> union Storage {
    double align;
    unsigned char bytes[sizeof(T)+4];
};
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
        assert(sizeof(Node)==28);
        unsigned count=trial%3==0?0:(trial%3==1?1:3);
        unsigned fake[3]={0,7,0};
        if(count){
            Node* nodes[3];
            for(unsigned i=0;i<count;++i){
                nodes[i]=new(malloc(sizeof(Node))) Node();
                if(trial&4){
                    Handle& handle=nodes[i]->_M_value_field.second;
                    assert(!word(&handle,1));
                    void* ptr=fake;
                    memcpy(reinterpret_cast<unsigned char*>(&handle)+4,&ptr,4);
                    ++fake[1];
                }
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
        assert(fake[1]==7);
    }
    puts("004e76df_TEST PASS 4096 morph map lifetimes");
    return 0;
}
