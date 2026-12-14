// Leaf: ?Take@?$PKCFrallocStatic@UPKCTRRedblackNode@@@@UAEPAUPKCTRRedblackNode@@XZ
// Descriptive: libpk node allocator, from the ring in the tree constructor and the PKCFrallocStatic.h diagnostics.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"

template<class T> T* PKCFrallocStatic<T>::Take()
{
    if (!AvailableCount)
        return 0;
    T* node = FreeList[GetReadIndex()];
    --AvailableCount;
    return node;
}
template PKCTRRedblackNode* PKCFrallocStatic<PKCTRRedblackNode>::Take();
