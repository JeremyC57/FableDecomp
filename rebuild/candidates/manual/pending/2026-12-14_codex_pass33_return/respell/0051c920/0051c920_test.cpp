#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef FABLE_TEST_REAL_POINTERS
class CStaticMapGenerationVisibiilityInfo {
public:
    struct CMapDesc;
};
namespace std {
    template<class T> class allocator;
    template<class T, class A = allocator<T> > class vector {
    public:
        void _M_fill_insert(T*, unsigned, const T&);
    };
}
#else
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STATIC_MAP_VISIBILITY_PASS32
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CStaticMapGenerationVisibiilityInfo.h"
#endif

typedef CStaticMapGenerationVisibiilityInfo::CMapDesc MapDesc;
#ifndef FABLE_TEST_REAL_POINTERS
template void std::vector<MapDesc>::_M_insert_overflow(MapDesc*, const MapDesc&, const std::__false_type&, unsigned, bool);
template MapDesc* __fastcall std::__copy_backward(MapDesc*, MapDesc*, MapDesc*, const std::random_access_iterator_tag&, int*);
#endif

namespace {
struct Node {
    bool color;
    Node *parent, *left, *right;
    long key;
};
struct Image {
    Node* header;
    unsigned count, compare;
};
struct Storage {
    unsigned guard;
    Image *first, *last, *end;
    unsigned finalGuard;
};

void seed(Image& dst, long key) {
    Node* header = static_cast<Node*>(malloc(sizeof(Node)));
    assert(header);
    dst.header = header;
    dst.count = key ? 1 : 0;
    dst.compare = 0;
    header->color = 0;
    header->parent = 0;
    header->left = header->right = header;
    if (key) {
        Node* root = static_cast<Node*>(malloc(sizeof(Node)));
        assert(root);
        root->parent = header;
        root->left = root->right = 0;
        root->key = key;
        root->color = 1;
        header->parent = header->left = header->right = root;
    }
}
void check(const Image& obj, long key) {
    Node* h = obj.header;
    assert(h && !h->color && obj.count == (key ? 1 : 0));
    if (key) {
        Node* root = h->parent;
        assert(root && h->left == root && h->right == root && root->parent == h);
        assert(root->color == 1 && !root->left && !root->right && root->key == key);
    } else {
        assert(!h->parent && h->left == h && h->right == h);
    }
}
void release(Image& obj) {
    free(obj.header->parent);
    free(obj.header);
}
void test(unsigned trial) {
    unsigned n = 1 + trial % 9;
    unsigned count = (trial / 9) % 7;
    unsigned offset = (trial / 63) % (n + 1);
    unsigned capacity = n + ((trial / 11) % 8);
    Storage data;
    data.guard = data.finalGuard = 0x35940265u;
    data.first = static_cast<Image*>(malloc(capacity * sizeof(Image)));
    assert(data.first);
    data.last = data.first + n;
    data.end = data.first + capacity;
    long keys[9];
    for (unsigned i = 0; i < n; ++i) {
        keys[i] = (trial+i)%5 ? 127*i + trial + 1 : 0;
        seed(data.first[i], keys[i]);
    }
    Image added;
    long value = trial % 3 ? -long(trial+1) : 0;
    seed(added, value);
    unsigned idx = (trial / 7) % n;
    bool internal = (trial & 8) != 0;
    Image& source = internal ? data.first[idx] : added;
    std::vector<MapDesc>* items = reinterpret_cast<std::vector<MapDesc>*>(&data.first);
    Image* before = data.first;
    items->_M_fill_insert(reinterpret_cast<MapDesc*>(data.first + offset), count,
                          *reinterpret_cast<MapDesc*>(&source));
    assert(data.guard == 0x35940265u && data.finalGuard == data.guard);
    assert(data.first + n + count == data.last);
    assert(data.end == data.first + (n + count <= capacity ? capacity : n + (count > n ? count : n)));
    assert((data.first == before) == (n + count <= capacity));
    check(added, value);
    for (unsigned i = 0; i < n + count; ++i) {
        long expected = i < offset ? keys[i] : i >= offset + count ? keys[i-count] : internal ? keys[idx] : value;
        check(data.first[i], expected);
        assert(data.first[i].header != added.header);
        if (expected) assert(data.first[i].header->parent != added.header->parent);
        for (unsigned j = 0; j < i; ++j) {
            assert(data.first[i].header != data.first[j].header);
            if (expected) assert(data.first[i].header->parent != data.first[j].header->parent);
        }
    }
    for (unsigned i = 0; i < n + count; ++i) release(data.first[i]);
    free(data.first);
    release(added);
}
}
int main() {
    assert(sizeof(Image) == 12 && sizeof(Node) == 20);
    for (unsigned i = 0; i < 4096; ++i) test(i);
    puts("4096 map insertions with independent red-black tree checks\n0051c920_TEST PASS");
    return 0;
}
