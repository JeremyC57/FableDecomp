// Leaf: ?Remove@?$PKCTRList@VCUnprovenListItem_012b39b8@@@@UAEXPAVCUnprovenListItem_012b39b8@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 8. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b39b8;

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CUnprovenListItem_012b39b8>::Remove(CUnprovenListItem_012b39b8* item);
