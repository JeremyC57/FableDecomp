// Leaf: ??1?$PKCFrallocStatic@VCUnprovenFrallocElement_00C22920@@@@QAE@XZ
// Flags: /O2 /Oy /W3
#include <new>
void __cdecl operator delete[](void*) throw();
#define FABLE_RETAIL_PK_FRALLOC_TEARDOWN_PASS32
#include "libpk/PKCFrallocStatic.h"

template<class T> PKCFrallocStatic<T>::~PKCFrallocStatic()
{
    delete[] FreeList;
    delete[] m_pData;
}
template PKCFrallocStatic<CUnprovenFrallocElement_00C22920>::~PKCFrallocStatic();
