// Leaf: ?Add@?$PKCTRList@VCUnprovenListItem_012b3978@@@@UAEXPAVCUnprovenListItem_012b3978@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 9. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3978;

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CUnprovenListItem_012b3978>::Add(CUnprovenListItem_012b3978* item);
