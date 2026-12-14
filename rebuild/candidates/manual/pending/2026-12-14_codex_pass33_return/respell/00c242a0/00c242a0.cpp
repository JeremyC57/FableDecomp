// Leaf: ?GetReadIndex@?$PKCFrallocStatic@VCSoundEventGroup@@@@QBEJXZ
// Flags: /O2 /Oy /W3
// Descriptive: CSoundEventGroup array, paired allocation and teardown in CSoundEventSet. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

template<class T> long PKCFrallocStatic<T>::GetReadIndex() const
{
    long index = static_cast<long>(WriteIndex - AvailableCount);
    if (index < 0)
        index += m_count;
    return index;
}
template long PKCFrallocStatic<CSoundEventGroup>::GetReadIndex() const;
