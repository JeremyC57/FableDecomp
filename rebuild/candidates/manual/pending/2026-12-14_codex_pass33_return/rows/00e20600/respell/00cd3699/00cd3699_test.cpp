#include <stdio.h>
#include <assert.h>
struct ClearProbe;
#define private private: friend struct ClearProbe; private
#define protected protected: friend struct ClearProbe; protected
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP_CLEAR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_map.h"
#undef protected
#undef private
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> Subject;
typedef Subject::value_type Value;
typedef std::_Rb_tree<CCharString, Value, std::_Select1st<Value>, std::less<CCharString>, std::allocator<Value> > Tree;
typedef std::_Rb_tree_node<Value> Node;

namespace {
unsigned expectedCount, erases;
Node* expectedRoot;
Tree* expectedTree;
}

// Only _M_erase consumes the pointer. It must receive the old root before the
// caller clears the count or rewrites any of the sentinel links.
template<> inline void Tree::_M_erase(Node* root)
{
    assert(this == expectedTree && _M_node_count == expectedCount);
    assert(root == expectedRoot && root && this->_M_header._M_data->_M_parent == root);
    ++erases;
}

struct ClearProbe {
    static void exercise(Subject& subject, unsigned count, unsigned seed)
    {
        Tree& tree = subject._M_t;
        Node* header = tree._M_header._M_data;
        // The callback observes opaque, distinct identities and never
        // dereferences the storage supplied for the synthetic subtree.
        union Slot { void* align; unsigned char space[sizeof(Node)]; } nodes[5];
        Node* root = reinterpret_cast<Node*>(&nodes[seed % 5]);
        Node* left = reinterpret_cast<Node*>(&nodes[(seed + 1) % 5]);
        Node* right = reinterpret_cast<Node*>(&nodes[(seed + 2) % 5]);
        assert(header && !tree._M_node_count);
        if (count) {
            tree._M_node_count = count;
            header->_M_parent = root;
            header->_M_left = count > 1 ? left : root;
            header->_M_right = count > 2 ? right : root;
        }
        erases = 0;
        expectedTree = &tree;
        expectedRoot = root;
        expectedCount = count;
        for (int step = 0; step != 2; ++step) {
            subject.clear();
            assert(erases == (count ? 1U : 0U));
            assert(!tree._M_node_count && tree._M_header._M_data == header);
            assert(!header->_M_parent && header->_M_left == header && header->_M_right == header);
        }
    }
    static void bind()
    {
        void (Tree::*fn)(Node*) = &Tree::_M_erase;
        assert(fn);
    }
};
int main()
{
    ClearProbe::bind();
    Subject subjects[2];
    for (unsigned i = 0; i < 512; ++i)
        ClearProbe::exercise(subjects[i & 1], (i / 2) % 32, i);
    puts("00cd3699_TEST PASS 512 clear and repeat cases");
    return 0;
}
