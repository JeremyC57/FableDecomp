// Leaf: ?TransferAllFrom@CDriverIndexList@@UAEXPAV?$PKCTRList@USDriverIndexNode@@@@@Z
// Retail 0x00C3AEB0. Slot 16 at 012b5530 and 012b5578 reserves the combined count, then drains the source through slots 11 and 8, adding each item through slot 9. CBankProcessor 00c2e0c0 constructs the driver map at +0x0c through 00c3abf0. The driver comparator uses getter 00c3ab20 for the index at +4 of a pointer and index pair.
#include "libpk/PKCTRList.h"
struct SDriverIndexNode;

class CDriverIndexList : public PKCTRList<SDriverIndexNode> {
public:
    virtual void TransferAllFrom(PKCTRList<SDriverIndexNode>* source);
};

void CDriverIndexList::TransferAllFrom(PKCTRList<SDriverIndexNode>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (SDriverIndexNode* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
