// Leaf: ?GetReadIndex@?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QBEJXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"

// Descriptive: the oldest ring entry is the write index minus the outstanding free count.
template<class T> long PKCFrallocStatic<T>::GetReadIndex() const
{
    long index = static_cast<long>(WriteIndex - AvailableCount);
    if (index < 0)
        index += m_count;
    return index;
}
template long PKCFrallocStatic<PKCTRRedblackNode>::GetReadIndex() const;
