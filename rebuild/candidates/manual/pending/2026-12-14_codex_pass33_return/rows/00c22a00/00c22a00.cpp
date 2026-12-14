// Flags: /O2 /Oy /W3
// Descriptive: libpk pool of red-black nodes, identified through the seven event-set allocators.
// Leaf: ??1?$PKCFrallocStatic@UPKCTRRedblackNode@@@@QAE@XZ
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCFrallocStatic.h"

#include <new>
void __cdecl operator delete[](void*) throw();
template<class T> PKCFrallocStatic<T>::~PKCFrallocStatic() throw()
{
    delete[] FreeList;
    delete[] m_pData;
}
template PKCFrallocStatic<PKCTRRedblackNode>::~PKCFrallocStatic();
