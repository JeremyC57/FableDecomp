// CPtrArray<CTableRow*>::Grow(unsigned long extra) -- a block with extra more slots, the old pointers copied over
// Leaf: ?Grow@?$CPtrArray@PAVCTableRow@@@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C34D40, 90 bytes, `ret 4`. Callers: 0x00C34F30 and 0x00C35050.
// Shape: the same body as the other two Grow instances; the whole old block is copied, not only the used part.
// Names: descriptive (libpk has no PDB and no RTTI).
#define FABLE_RETAIL_CITEM_TABLES
#define FABLE_RETAIL_CITEM_TABLE_CLASSES
#include "libpk/CItem.h"

#include <string.h>
void* __cdecl operator new[](unsigned int size);

template <class T>
void CPtrArray<T>::Grow(unsigned long extra)
{
    T* data = new T[m_capacity + extra];
    if (m_capacity) {
        memcpy(data, m_data, m_capacity * sizeof(T));
        delete[] m_data;
    }
    m_data = data;
    m_capacity += extra;
}
template void CPtrArray<CTableRow*>::Grow(unsigned long);
