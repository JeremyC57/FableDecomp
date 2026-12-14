// Leaf: ?Find@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEPAVCUnprovenListItem_012b3a38@@PBV2@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 7. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3a38;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CUnprovenListItem_012b3a38* PKCTRList<CUnprovenListItem_012b3a38>::Find(const CUnprovenListItem_012b3a38* item);
