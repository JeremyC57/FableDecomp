//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c242a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
