// Leaf: ?Remove@?$PKCTRList@VCUnprovenListItem_012b3938@@@@UAEXPAVCUnprovenListItem_012b3938@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 8. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3938;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CUnprovenListItem_012b3938>::Remove(CUnprovenListItem_012b3938* item);
