// Leaf: ?Grow@?$CPtrArray@PAUCBlendEntry@@@@QAEXK@Z
// CPtrArray<CBlendEntry*>::Grow(unsigned long) -- a larger array, the old entries copied, the old array freed.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E640.
#include <string.h>
#ifdef _MSC_VER
void* operator new[](unsigned int); void operator delete[](void*);
#endif
#include "libpk/CPtrArray.h"
struct CBlendEntry;
template <class T> void CPtrArray<T>::Grow(unsigned long extra)
{
    T* data = new T[m_capacity + extra];
    if (m_capacity) {
        memcpy(data, m_data, m_capacity * sizeof(T));
        delete[] m_data;
    }
    m_data = data;
    m_capacity += extra;
}
template void CPtrArray<CBlendEntry*>::Grow(unsigned long);
