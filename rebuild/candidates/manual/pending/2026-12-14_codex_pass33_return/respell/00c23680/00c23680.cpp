// Leaf: ?Find@?$PKCTRList@VCUnprovenListItem_012b3978@@@@UAEPAVCUnprovenListItem_012b3978@@PBV2@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 7. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3978;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CUnprovenListItem_012b3978* PKCTRList<CUnprovenListItem_012b3978>::Find(const CUnprovenListItem_012b3978* item);
