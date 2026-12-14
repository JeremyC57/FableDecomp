#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/fable_script_cutscene.h"
typedef std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> Cast;
typedef std::_Rb_tree<CCharString,Cast::value_type,std::_Select1st<Cast::value_type>,std::less<CCharString>,std::allocator<Cast::value_type> > CastTree;

typedef std::_Rb_tree_node<Cast::value_type> Node;
struct Header { std::_Rb_tree_node_base* head; unsigned long count; };
static int erased;
static Node* expected;
static CastTree* active;
#ifndef FABLE_TEST_WITH_CAST_ERASE
template<> inline void CastTree::_M_erase(Node* node) {
    assert(this==active && node==expected && node && !erased++);
    free(node);
}
#endif
int main() {
    typedef CastTree Subject;
    union { double alignment; unsigned char buf[sizeof(Subject)]; } image;
    for(int i=0;i<4096;++i) {
        memset(&image,i&255,sizeof(image));
        Subject* object=new(image.buf) Subject(std::less<CCharString>(),std::allocator<Cast::value_type>());
        active=reinterpret_cast<CastTree*>(object);
        Header* view=reinterpret_cast<Header*>(object);
        std::_Rb_tree_node_base* head=view->head;
        assert(!view->count && head && !head->_M_color && !head->_M_parent);
        assert(head->_M_left==head && head->_M_right==head);
        erased=0;
        if(i&1) {
            expected=static_cast<Node*>(calloc(1,sizeof(Node)));
            view->count=1;
            head->_M_parent=head->_M_left=head->_M_right=expected;
            expected->_M_parent=head;
        }
        if((i&3)==3) {
            active->clear();
            assert(!view->count && !head->_M_parent && head->_M_left==head && head->_M_right==head);
        }
        object->~Subject();
        assert(erased==(i&1));
    }
    puts("00cdbeb0_TEST PASS 4096 cast controls");
    return 0;
}
