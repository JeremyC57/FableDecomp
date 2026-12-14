// Leaf: ??1?$PKCFrallocStatic@VCSoundEvent@@@@QAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: the sound-event allocator constructed by the event set at 00C222D0.
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void __cdecl operator delete[](void*);

template<class T> PKCFrallocStatic<T>::~PKCFrallocStatic()
{
    delete[] FreeList;
    delete[] m_pData;
}

template PKCFrallocStatic<CSoundEvent>::~PKCFrallocStatic();
