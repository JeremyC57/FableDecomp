// Leaf: ??1?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: CSoundEventGroup array, paired allocation and teardown in CSoundEventSet. See PROOF.md.
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void __cdecl operator delete[](void*);

template<class T> PKCFrallocStatic<T>::~PKCFrallocStatic()
{
    delete[] FreeList;
    delete[] m_pData;
}

template PKCFrallocStatic<CSoundEventGroup>::~PKCFrallocStatic();
