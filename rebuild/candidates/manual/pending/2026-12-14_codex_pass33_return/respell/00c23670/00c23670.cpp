// Leaf: ?MorphToTree@?$PKCTRList@VCUnprovenListItem_012b3978@@@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 6. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3978;

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CUnprovenListItem_012b3978>::MorphToTree();
